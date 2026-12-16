      * ==================================================================
      * COPYBOOK : EXPO004L - OFFSHORE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPO004L.
           05  EXPO-REC-TYPE        PIC X(2).
           05  EXPO-EXPOSURE-NO           PIC X(12).
           05  EXPO-OFFSHORE-REF          PIC X(16).
           05  EXPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPO-PERIL-CODE            PIC X(4).
           05  EXPO-PORT-OF-LOADING       PIC X(5).
           05  EXPO-PRIORITY              PIC S9(9) COMP.
           05  EXPO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPO-CONTACT-EMAIL         PIC X(80).
           05  EXPO-CURRENCY-CODE         PIC X(3).
           05  EXPO-FILLER          PIC X(37).
