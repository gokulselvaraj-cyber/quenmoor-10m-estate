      * ==================================================================
      * COPYBOOK : CERP06YN - NORDIC1PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP06YN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-CREATED-TS            PIC X(26).
           05  CERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-BROKER-REF            PIC X(14).
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-SETTLEMENT-DATE       PIC 9(8).
           05  CERP-SETTLEMENT-DATE-R REDEFINES CERP-SETTLEMENT-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERP-STATUS-CODE           PIC X(3).
           05  CERP-QUANTITY              PIC S9(9) COMP.
           05  CERP-LINE-COUNT            PIC S9(9) COMP.
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-VESSEL-NAME           PIC X(40).
           05  CERP-CANCELLED-FLAG        PIC X.
           05  CERP-FILLER          PIC X(39).
