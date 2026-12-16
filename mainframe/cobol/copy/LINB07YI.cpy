      * ==================================================================
      * COPYBOOK : LINB07YI - GULF1BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB07YI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(16).
           05  LINB-SURVEYOR-REF          PIC X(12).
           05  LINB-CREATED-TS            PIC X(26).
           05  LINB-VOYAGE-REF            PIC X(16).
           05  LINB-SETTLEMENT-DATE       PIC 9(8).
           05  LINB-SETTLEMENT-DATE-R REDEFINES LINB-SETTLEMENT-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-REMARKS               PIC X(120).
           05  LINB-EXPIRY-DATE           PIC 9(8).
           05  LINB-EXPIRY-DATE-R REDEFINES LINB-EXPIRY-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-PORT-OF-LOADING       PIC X(5).
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-FILLER          PIC X(34).
