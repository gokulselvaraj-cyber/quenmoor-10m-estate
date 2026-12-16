      * ==================================================================
      * COPYBOOK : PAYS0004 - STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0004.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-VOYAGE-REF            PIC X(16).
           05  PAYS-CREATED-TS            PIC X(26).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-EFFECTIVE-DATE        PIC 9(8).
           05  PAYS-EFFECTIVE-DATE-R REDEFINES PAYS-EFFECTIVE-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-CURRENCY-CODE         PIC X(3).
           05  PAYS-BROKER-REF            PIC X(14).
           05  PAYS-EXPIRY-DATE           PIC 9(8).
           05  PAYS-EXPIRY-DATE-R REDEFINES PAYS-EXPIRY-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-CONTACT-EMAIL         PIC X(80).
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-FILLER          PIC X(20).
