      * ==================================================================
      * COPYBOOK : EXPF00MX - EMEA FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF00MX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(10).
           05  EXPF-UPDATED-TS            PIC X(26).
           05  EXPF-EXPIRY-DATE           PIC 9(8).
           05  EXPF-EXPIRY-DATE-R REDEFINES EXPF-EXPIRY-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-VOYAGE-REF            PIC X(16).
           05  EXPF-SETTLEMENT-DATE       PIC 9(8).
           05  EXPF-SETTLEMENT-DATE-R REDEFINES EXPF-SETTLEMENT-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-CREATED-BY            PIC X(12).
           05  EXPF-TREATY-REF            PIC X(12).
           05  EXPF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-FILLER          PIC X(25).
