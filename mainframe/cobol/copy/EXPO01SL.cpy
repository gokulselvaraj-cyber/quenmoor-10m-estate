      * ==================================================================
      * COPYBOOK : EXPO01SL - AMER OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO01SL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(12).
           05  EXPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPO-VESSEL-NAME           PIC X(40).
           05  EXPO-TREATY-REF            PIC X(12).
           05  EXPO-FILLER          PIC X(37).
