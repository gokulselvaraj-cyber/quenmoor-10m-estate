      * ==================================================================
      * COPYBOOK : EXPO04KL - LEVANT OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO04KL.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(10).
           05  EXPO-REMARKS               PIC X(120).
           05  EXPO-TREATY-REF            PIC X(12).
           05  EXPO-APPROVED-FLAG         PIC X.
           05  EXPO-CANCELLED-FLAG        PIC X.
           05  EXPO-SURVEYOR-REF          PIC X(12).
           05  EXPO-INSURED-NAME          PIC X(60).
           05  EXPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPO-PERIL-CODE            PIC X(4).
           05  EXPO-UPDATED-TS            PIC X(26).
           05  EXPO-CONTACT-EMAIL         PIC X(80).
           05  EXPO-LINE-COUNT            PIC S9(9) COMP.
           05  EXPO-FILLER          PIC X(37).
