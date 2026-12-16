      * ==================================================================
      * COPYBOOK : EXPO07WL - GULF1OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO07WL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(10).
           05  EXPO-STATUS-CODE           PIC X(3).
           05  EXPO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPO-LINE-COUNT            PIC S9(9) COMP.
           05  EXPO-QUANTITY              PIC S9(9) COMP.
           05  EXPO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPO-VOYAGE-REF            PIC X(16).
           05  EXPO-CANCELLED-FLAG        PIC X.
           05  EXPO-CREATED-BY            PIC X(12).
           05  EXPO-COUNTRY-CODE          PIC X(2).
           05  EXPO-PRIORITY              PIC S9(9) COMP.
           05  EXPO-FILLER          PIC X(37).
