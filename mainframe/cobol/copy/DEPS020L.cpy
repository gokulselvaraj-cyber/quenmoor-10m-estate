      * ==================================================================
      * COPYBOOK : DEPS020L - AMER STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS020L.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(12).
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-PERIL-CODE            PIC X(4).
           05  DEPS-CREATED-TS            PIC X(26).
           05  DEPS-CONTACT-EMAIL         PIC X(80).
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-STATUS-CODE           PIC X(3).
           05  DEPS-CANCELLED-FLAG        PIC X.
           05  DEPS-FILLER          PIC X(37).
