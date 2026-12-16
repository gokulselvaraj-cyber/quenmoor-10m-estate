      * ==================================================================
      * COPYBOOK : EXPO05OL - APAC1OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO05OL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(16).
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPO-VESSEL-NAME           PIC X(40).
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-FILLER          PIC X(37).
