      * ==================================================================
      * COPYBOOK : CONC04KA - LEVANT CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC04KA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(16).
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-BROKER-REF            PIC X(14).
           05  CONC-PORT-OF-LOADING       PIC X(5).
           05  CONC-SETTLEMENT-DATE       PIC 9(8).
           05  CONC-SETTLEMENT-DATE-R REDEFINES CONC-SETTLEMENT-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-STATUS-CODE           PIC X(3).
           05  CONC-FILLER          PIC X(26).
