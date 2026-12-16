      * ==================================================================
      * COPYBOOK : DEPS02KL - NORDIC STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS02KL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(10).
           05  DEPS-INSURED-NAME          PIC X(60).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-CREATED-TS            PIC X(26).
           05  DEPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-BROKER-REF            PIC X(14).
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPS-FILLER          PIC X(37).
