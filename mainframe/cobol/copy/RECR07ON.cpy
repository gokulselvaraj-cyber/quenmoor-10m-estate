      * ==================================================================
      * COPYBOOK : RECR07ON - IBERIA1REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR07ON.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-PORT-OF-DISCHARGE     PIC X(5).
           05  RECR-EFFECTIVE-DATE        PIC 9(8).
           05  RECR-EFFECTIVE-DATE-R REDEFINES RECR-EFFECTIVE-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-QUANTITY              PIC S9(9) COMP.
           05  RECR-CARGO-CLASS           PIC X(4).
           05  RECR-FILLER          PIC X(39).
