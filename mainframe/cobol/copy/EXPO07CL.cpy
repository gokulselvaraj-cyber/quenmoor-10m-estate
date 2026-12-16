      * ==================================================================
      * COPYBOOK : EXPO07CL - IBERIA1OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO07CL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(10).
           05  EXPO-LINE-COUNT            PIC S9(9) COMP.
           05  EXPO-CREATED-TS            PIC X(26).
           05  EXPO-PORT-OF-LOADING       PIC X(5).
           05  EXPO-PERIL-CODE            PIC X(4).
           05  EXPO-BROKER-REF            PIC X(14).
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-TREATY-REF            PIC X(12).
           05  EXPO-CANCELLED-FLAG        PIC X.
           05  EXPO-FILLER          PIC X(37).
