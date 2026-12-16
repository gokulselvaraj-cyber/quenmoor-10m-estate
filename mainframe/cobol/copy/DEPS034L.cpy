      * ==================================================================
      * COPYBOOK : DEPS034L - IBERIA STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS034L.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(10).
           05  DEPS-STATUS-CODE           PIC X(3).
           05  DEPS-BROKER-REF            PIC X(14).
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-VOYAGE-REF            PIC X(16).
           05  DEPS-CANCELLED-FLAG        PIC X.
           05  DEPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-PRIORITY              PIC S9(9) COMP.
           05  DEPS-EXPIRY-DATE           PIC 9(8).
           05  DEPS-EXPIRY-DATE-R REDEFINES DEPS-EXPIRY-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-CREATED-TS            PIC X(26).
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-LIEN-FLAG             PIC X.
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-FILLER          PIC X(37).
