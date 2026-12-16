      * ==================================================================
      * COPYBOOK : PAYS06O4 - NORDIC1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS06O4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-UPDATED-TS            PIC X(26).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-CANCELLED-FLAG        PIC X.
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-VESSEL-NAME           PIC X(40).
           05  PAYS-PORT-OF-LOADING       PIC X(5).
           05  PAYS-COUNTRY-CODE          PIC X(2).
           05  PAYS-EXPIRY-DATE           PIC 9(8).
           05  PAYS-EXPIRY-DATE-R REDEFINES PAYS-EXPIRY-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-FILLER          PIC X(20).
