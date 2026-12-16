      * ==================================================================
      * COPYBOOK : EXPO02WL - IBERIA OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO02WL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(16).
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-COUNTRY-CODE          PIC X(2).
           05  EXPO-VOYAGE-REF            PIC X(16).
           05  EXPO-EXPIRY-DATE           PIC 9(8).
           05  EXPO-EXPIRY-DATE-R REDEFINES EXPO-EXPIRY-DATE.
               10  EXPO-YYYY  PIC 9(4).
               10  EXPO-MM    PIC 99.
               10  EXPO-DD    PIC 99.
           05  EXPO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-FILLER          PIC X(37).
