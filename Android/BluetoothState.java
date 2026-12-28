

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.widget.Toast;

import java.util.ArrayList;


public class BluetoothState extends BroadcastReceiver {
    public ArrayList<BluetoothDevice> btDevices = new ArrayList<>();

    //public DeviceListAdapter mDeviceListAdapter;

    @Override
    public void onReceive(Context context, Intent intent) {

        String action = intent.getAction();
        int state;
        BluetoothDevice bluetoothDevice = null;

        switch (action) {
            case BluetoothAdapter.ACTION_STATE_CHANGED:
                if (action.equals(BluetoothAdapter.ACTION_STATE_CHANGED)) {
                    state = intent.getIntExtra(BluetoothAdapter.EXTRA_STATE, BluetoothAdapter.ERROR);
                    if (state == BluetoothAdapter.STATE_OFF) {
                        Toast.makeText(context, "Bluetooth is off", Toast.LENGTH_SHORT).show();
                        //Log.d("BroadcastActions", "Bluetooth is off");
                    } else if (state == BluetoothAdapter.STATE_TURNING_OFF) {
                        Toast.makeText(context, "Bluetooth is turning off", Toast.LENGTH_SHORT).show();
                        //Log.d("BroadcastActions", "Bluetooth is turning off");
                    } else if (state == BluetoothAdapter.STATE_ON) {
                        //Log.d("BroadcastActions", "Bluetooth is on");
                        Toast.makeText(context, "Bluetooth is turning on", Toast.LENGTH_SHORT).show();
                    }
                }
                else if (action.equals(BluetoothAdapter.ACTION_SCAN_MODE_CHANGED)) {

                    int mode = intent.getIntExtra(BluetoothAdapter.EXTRA_SCAN_MODE, BluetoothAdapter.ERROR);
                    switch (mode) {
                        //Device is in Discoverable Mode
                        case BluetoothAdapter.SCAN_MODE_CONNECTABLE_DISCOVERABLE:
                            //Log.d(TAG, "mBroadcastReceiver2: Discoverability Enabled.");
                            break;
                        //Device not in discoverable mode
                        case BluetoothAdapter.SCAN_MODE_CONNECTABLE:
                            //Log.d(TAG, "mBroadcastReceiver2: Discoverability Disabled. Able to receive connections.");
                            break;
                        case BluetoothAdapter.SCAN_MODE_NONE:
                            //Log.d(TAG, "mBroadcastReceiver2: Discoverability Disabled. Not able to receive connections.");
                            break;
                        case BluetoothAdapter.STATE_CONNECTING:
                            //Log.d(TAG, "mBroadcastReceiver2: Connecting....");
                            break;
                        case BluetoothAdapter.STATE_CONNECTED:
                            //Log.d(TAG, "mBroadcastReceiver2: Connected.");
                            break;
                    }

                }
                else if (action.equals(BluetoothDevice.ACTION_FOUND)) {
                    if (btDevices != null) {
                        BluetoothDevice device = intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
                        btDevices.add(device);
                        //Log.d(TAG, "onReceive: " + device.getName() + ": " + device.getAddress());
                        //mDeviceListAdapter = new DeviceListAdapter(context, R.layout.device_adapter_view, mBTDevices);
                        ///lvNewDevices.setAdapter(mDeviceListAdapter);
                    }
                }
                else
                if(action.equals(BluetoothDevice.ACTION_BOND_STATE_CHANGED)){
                    BluetoothDevice mDevice = intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
                    //3 cases:
                    //case1: bonded already
                    if (mDevice.getBondState() == BluetoothDevice.BOND_BONDED){
                        //Log.d(TAG, "BroadcastReceiver: BOND_BONDED.");
                        //inside BroadcastReceiver4
                        bluetoothDevice = mDevice;
                    }
                    //case2: creating a bone
                    if (mDevice.getBondState() == BluetoothDevice.BOND_BONDING) {
                        //Log.d(TAG, "BroadcastReceiver: BOND_BONDING.");
                    }
                    //case3: breaking a bond
                    if (mDevice.getBondState() == BluetoothDevice.BOND_NONE) {
                        //Log.d(TAG, "BroadcastReceiver: BOND_NONE.");
                    }
                }
                break;
                case BluetoothDevice.ACTION_ACL_CONNECTED:
                bluetoothDevice = intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
                Toast.makeText(context, "Connected to " + bluetoothDevice.getName(),
                        Toast.LENGTH_SHORT).show();
                //Log.d("BroadcastActions", "Connected to "+bluetoothDevice.getName());
                break;

            case BluetoothDevice.ACTION_ACL_DISCONNECTED:
                bluetoothDevice = intent.getParcelableExtra(BluetoothDevice.EXTRA_DEVICE);
                Toast.makeText(context, "Disconnected from " + bluetoothDevice.getName(),
                        Toast.LENGTH_SHORT).show();
                break;
        }
    }

}

