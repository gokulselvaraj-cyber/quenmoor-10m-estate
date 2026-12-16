      * ==================================================================
      * COPYBOOK : EXPO02CL - NORDIC OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO02CL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(10).
           05  EXPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-PORT-OF-LOADING       PIC X(5).
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-FILLER          PIC X(37).
