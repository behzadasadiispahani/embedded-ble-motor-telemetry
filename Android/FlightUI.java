
	{
        ui_img_button = view.findViewById(R.id.ui_img_button);
        ui_img_button.setOnLongClickListener(new View.OnLongClickListener() {
            @Override
            public boolean onLongClick(View v) {
                if (!isConnectionReady) {
                    ///////////////////////////////////
                    ui_txtml.setText("0%");
                    ui_txtmr.setText("0%");
                    ui_seekr.setProgress(0);
                    ui_seekl.setProgress(0);
                    cmd = new byte[]{(byte) 0xAF, 0x04, 0x00, 0x00, 0x00, 0x00, 0x04, (byte) 0xFA};

                    synchronized (BackgroundService.data) {
                        BackgroundService.data.set(0,cmd);
                    }
                    Toast.makeText(References.context, "Device Is Not Connected", Toast.LENGTH_SHORT).show();
                    vib.vibrate(1000);
                    return false;
                }
                if (!isTurnOn) {
                    ui_img_button.setImageResource(R.mipmap.start);
                    isTurnOn = true;
                    vib.vibrate(100);
                    ui_seekspeed.setProgress(1);
                    ui_seekprecentage.setProgress(1);
                    ui_seekprecentage.setEnabled(true);
                    ui_seekl.setProgress(1);
                    ui_seekr.setProgress(1);
                } else {
                    roll = pitch = azimuth = 0;
                    ///////////////////////////////////
                    cmd = new byte[]{(byte) 0xAF, 0x04, 0x00, 0x00, 0x00, 0x00, 0x04, (byte) 0xFA};

                    synchronized (BackgroundService.data) {
                        BackgroundService.data.set(0,cmd);
                    }

                    ui_img_button.setImageResource(R.mipmap.stop);
                    isTurnOn = false;
                    vib.vibrate(100);
                    ui_seekspeed.setProgress(0);
                    ui_seekprecentage.setProgress(0);
                    ui_seekprecentage.setEnabled(false);
                    ui_txtml.setText("0%");
                    ui_txtmr.setText("0%");
                    ui_seekr.setProgress(0);
                    ui_seekl.setProgress(0);
                }
                return true;
            }
        });
	}
		
    Bitmap Rotate(Bitmap source, float angle, ImageView img) {

        int width = source.getWidth();
        int height = source.getHeight();
        int newWidth = img.getHeight();
        int newHeight = img.getHeight();
        // calculate the scale - in this case = 0.4f
        float scaleWidth = ((float) newWidth) / width;
        float scaleHeight = ((float) newHeight) / height;

        Matrix matrix = new Matrix();
        matrix.postScale(scaleWidth, scaleHeight);
        matrix.postRotate((int) (angle * toDegree));
        //Bitmap scaledBitmap = Bitmap.createScaledBitmap(source, source.getWidth(), source.getHeight(), true);
        //bmp[0] = Bitmap.createBitmap(scaledBitmap, 0, 0, scaledBitmap.getWidth(), scaledBitmap.getHeight(), matrix, true);
        return Bitmap.createBitmap(source, 0, 0, width, height, matrix, true);

    }

    public static float[] getRotationMatrixFromOrientation(float[] o) {
        float[] xM = new float[9];
        float[] yM = new float[9];
        float[] zM = new float[9];

        float sinX = (float) Math.sin(o[1]);
        float cosX = (float) Math.cos(o[1]);
        float sinY = (float) Math.sin(o[2]);
        float cosY = (float) Math.cos(o[2]);
        float sinZ = (float) Math.sin(o[0]);
        float cosZ = (float) Math.cos(o[0]);

        // rotation about x-axis (pitch)
        xM[0] = 1.0f;
        xM[1] = 0.0f;
        xM[2] = 0.0f;
        xM[3] = 0.0f;
        xM[4] = cosX;
        xM[5] = sinX;
        xM[6] = 0.0f;
        xM[7] = -sinX;
        xM[8] = cosX;

        // rotation about y-axis (roll)
        yM[0] = cosY;
        yM[1] = 0.0f;
        yM[2] = sinY;
        yM[3] = 0.0f;
        yM[4] = 1.0f;
        yM[5] = 0.0f;
        yM[6] = -sinY;
        yM[7] = 0.0f;
        yM[8] = cosY;

        // rotation about z-axis (azimuth)
        zM[0] = cosZ;
        zM[1] = sinZ;
        zM[2] = 0.0f;
        zM[3] = -sinZ;
        zM[4] = cosZ;
        zM[5] = 0.0f;
        zM[6] = 0.0f;
        zM[7] = 0.0f;
        zM[8] = 1.0f;

        // rotation order is y, x, z (roll, pitch, azimuth)
        float[] resultMatrix = matrixMultiplication(xM, yM);
        resultMatrix = matrixMultiplication(zM, resultMatrix);
        return resultMatrix;
    }

    public static float[] matrixMultiplication(float[] A, float[] B) {
        float[] result = new float[9];

        result[0] = A[0] * B[0] + A[1] * B[3] + A[2] * B[6];
        result[1] = A[0] * B[1] + A[1] * B[4] + A[2] * B[7];
        result[2] = A[0] * B[2] + A[1] * B[5] + A[2] * B[8];

        result[3] = A[3] * B[0] + A[4] * B[3] + A[5] * B[6];
        result[4] = A[3] * B[1] + A[4] * B[4] + A[5] * B[7];
        result[5] = A[3] * B[2] + A[4] * B[5] + A[5] * B[8];

        result[6] = A[6] * B[0] + A[7] * B[3] + A[8] * B[6];
        result[7] = A[6] * B[1] + A[7] * B[4] + A[8] * B[7];
        result[8] = A[6] * B[2] + A[7] * B[5] + A[8] * B[8];

        return result;
    }

