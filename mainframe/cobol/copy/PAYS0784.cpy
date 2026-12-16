      * ==================================================================
      * COPYBOOK : PAYS0784 - IBERIA1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0784.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-COUNTRY-CODE          PIC X(2).
           05  PAYS-SETTLEMENT-DATE       PIC 9(8).
           05  PAYS-SETTLEMENT-DATE-R REDEFINES PAYS-SETTLEMENT-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-CANCELLED-FLAG        PIC X.
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-UPDATED-TS            PIC X(26).
           05  PAYS-EXPIRY-DATE           PIC 9(8).
           05  PAYS-EXPIRY-DATE-R REDEFINES PAYS-EXPIRY-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYS-FILLER          PIC X(20).
