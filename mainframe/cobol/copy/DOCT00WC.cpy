      * ==================================================================
      * COPYBOOK : DOCT00WC - EMEA TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT00WC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(12).
           05  DOCT-UPDATED-TS            PIC X(26).
           05  DOCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCT-EXPIRY-DATE           PIC 9(8).
           05  DOCT-EXPIRY-DATE-R REDEFINES DOCT-EXPIRY-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-QUANTITY              PIC S9(9) COMP.
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-LIEN-FLAG             PIC X.
           05  DOCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCT-FILLER          PIC X(28).
