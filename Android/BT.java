

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothSocket;
import android.content.Context;
import android.content.Intent;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;


import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.Set;
import java.util.UUID;

public class BT {

    //static int connectTimeout = 30 * 1000;
    //static int readTimeout = 10 * 1000;
    //private static int writeTimeout = 5 * 1000;
    //private static long timeout;
    public static boolean sendProgressWasFinished = true;
    public static boolean isConnectionLost = true;

    private static BluetoothAdapter mBluetoothAdapter;
    private static BluetoothSocket mmSocket;
    private static BluetoothDevice mmDevice = null;
    private static OutputStream mmOutputStream;
    private static InputStream mmInputStream;

    Context context;
    //Handler handler = new Handler(Looper.getMainLooper());


    public  static boolean IS_BT_SUPPORTED=true;
    public BT (Context context) {
        this.context = context;
        disconnect();
        BT.mBluetoothAdapter = BluetoothAdapter.getDefaultAdapter();
        if (BT.mBluetoothAdapter == null) {
            BT.IS_BT_SUPPORTED = false;
            return;
        }
    }

    public boolean isEnabled() {
        if (!BT.mBluetoothAdapter.isEnabled()) {
            FlightUI.isConnectionReady = false;
            BT.isConnectionLost = true;
            return false;
        }
        FlightUI.isConnectionReady = true;
        return true;
    }

    public void enable(boolean enDs) {
        /*
        Intent enableBluetooth = new Intent(BluetoothAdapter.ACTION_REQUEST_ENABLE);
        context.startActivity(enableBluetooth);
        */
        if(enDs) {
            new Thread(new Runnable() {
                @Override
                public void run() {
                    BT.mBluetoothAdapter.enable();
                }
            }).start();
        }else{
            new Thread(new Runnable() {
                @Override
                public void run() {
                    BT.mBluetoothAdapter.disable();
                }
            }).start();
        }
        disconnect();
    }


    void disconnect() {
        //region CLOSE BLUETOOTH
        try {
            //CustomNotify.notifyMe(this.context,"","","BT Close" );
            FlightUI.isConnectionReady = false;
            FlightUI.isTurnOn = false;
            BT.isConnectionLost = true;
            BT.sendProgressWasFinished = true;
            if (BT.mmOutputStream != null) {
                BT.mmOutputStream.close();
            }
            if (BT.mmInputStream != null) {
                BT.mmInputStream.close();
            }
            if (BT.mmSocket != null) {
                BT.mmSocket.close();
            }
            //myLabel.setText("Bluetooth Closed");
        } catch (Exception e) {
            //CustomNotify.notifyMe(this.context,"","","Ex on BT Closing " + e.toString());
            return;
        }
        //endregion CLOSE BLUETOOTH
    }

    public boolean findDevice(String deviceName){
        BT.mmDevice = null;
        Set<BluetoothDevice> pairedDevices = BT.mBluetoothAdapter.getBondedDevices();
        if (pairedDevices.size() > 0) {
            for (BluetoothDevice device : pairedDevices) {
                //CustomNotify.notifyMe(context, "", "", "BT Found " + device.getAddress() +"\t" + device.getName() );
                if (device.getName().toUpperCase().equals(deviceName.toUpperCase())) {
                    BT.mmDevice = device;
                    //if(Dst .equals(user.Bt_Serial)) {
                    break;
                    //}
                }
            }
        }
        if (BT.mmDevice == null) {
            disconnect();
            return false;
        }
        return  true;
    }

    public boolean createSocket() {
        //UUID UUIDaleatorio = UUID.randomUUID();
        // Standard SerialPortService ID
        //UUID uuid = UUID.fromString("11010000-0000-8000-1000-34fb009b805f");
        //mmSocket = mmDevice.createRfcommSocketToServiceRecord(uuid);
        try {
            //mmSocket  = mmDevice.createInsecureRfcommSocketToServiceRecord( UUID.randomUUID());
            //mmSocket  = mmDevice.createInsecureRfcommSocketToServiceRecord( mmDevice.getUuids()[0].getUuid());
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.ICE_CREAM_SANDWICH_MR1) {
                BT.mmSocket = BT.mmDevice.createRfcommSocketToServiceRecord(BT.mmDevice.getUuids()[0].getUuid());
            } else {
                BT.mmSocket = BT.mmDevice.createRfcommSocketToServiceRecord(UUID.randomUUID());
            }
        } catch (Exception e) {
            disconnect();
            //CustomNotify.notifyMe(context, "", "", "Ex on BT Socket " + e.toString());
            return false;
        }
        if (BT.mmSocket == null) {
            return false;
        }
        return true;
    }

    public boolean connectSocket(){
        try {
            BT.mmSocket.connect();
            BT.mmOutputStream = BT.mmSocket.getOutputStream();
            BT.mmInputStream = BT.mmSocket.getInputStream();
        } catch (Exception e) {
            disconnect();
            //CustomNotify.notifyMe(context, "", "", "Ex on BT Connect " + e.toString());
            return false;
        }
        if (BT.mmOutputStream == null || BT.mmInputStream == null) {
            return false;
        }
        FlightUI.isConnectionReady = true;
        return true;
    }

    public boolean writeData(byte[] command) {
        //public boolean sendData(final Context context, List<byte[]> command) {

        //region BLUETOOTH SENDING
        try {
            //CustomNotify.notifyMe(this.context,"","","BT Sending" );
            //Thread.sleep(1);
            BT.isConnectionLost = false;
            //BT.timeout = System.currentTimeMillis();
            //BT.mmOutputStream.write(new String(command, Charset.forName("UTF-8")).getBytes());
            BT.mmOutputStream.write(command);
            //LogCollector.SaveLog("log.html","","\nSent\t\t"+jsonForm.toString());
        } catch (Exception e) {
            disconnect();
            //CustomNotify.notifyMe(context, "", "", "Ex on BT Sending " + e.toString());
            return false;
        }
        //endregion BLUETOOTH SENDING
        FlightUI.isConnectionReady = true;
        return true;
    }

    public byte[] readData() {
        try {
            int bytesAvailable = BT.mmInputStream.available();
            if (bytesAvailable > 0) {
                byte[] packetBytes = new byte[bytesAvailable];
                int len = BT.mmInputStream.read(packetBytes);
                return  packetBytes;
            }
        }catch (Exception e){

        }
        return  null;
    }

}
