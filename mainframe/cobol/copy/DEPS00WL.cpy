      * ==================================================================
      * COPYBOOK : DEPS00WL - EMEA STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS00WL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(10).
           05  DEPS-SURVEYOR-REF          PIC X(12).
           05  DEPS-CARGO-CLASS           PIC X(4).
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-PERIL-CODE            PIC X(4).
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-PORT-OF-LOADING       PIC X(5).
           05  DEPS-BROKER-REF            PIC X(14).
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-VOYAGE-REF            PIC X(16).
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-FILLER          PIC X(37).
