      * ==================================================================
      * COPYBOOK : SALS07K9 - IBERIA1STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS07K9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(16).
           05  SALS-LINE-COUNT            PIC S9(9) COMP.
           05  SALS-CARGO-CLASS           PIC X(4).
           05  SALS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-COUNTRY-CODE          PIC X(2).
           05  SALS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALS-PORT-OF-DISCHARGE     PIC X(5).
           05  SALS-PORT-OF-LOADING       PIC X(5).
           05  SALS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALS-QUANTITY              PIC S9(9) COMP.
           05  SALS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-FILLER          PIC X(25).
