      * ==================================================================
      * COPYBOOK : DOCM05O0 - APAC1MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM05O0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(10).
           05  DOCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCM-CREATED-BY            PIC X(12).
           05  DOCM-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCM-REMARKS               PIC X(120).
           05  DOCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCM-FILLER          PIC X(16).
