      * ==================================================================
      * COPYBOOK : COMB01TI - AMER BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB01TI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-EXPIRY-DATE           PIC 9(8).
           05  COMB-EXPIRY-DATE-R REDEFINES COMB-EXPIRY-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-VOYAGE-REF            PIC X(16).
           05  COMB-CARGO-CLASS           PIC X(4).
           05  COMB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMB-SETTLEMENT-DATE       PIC 9(8).
           05  COMB-SETTLEMENT-DATE-R REDEFINES COMB-SETTLEMENT-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-LINE-COUNT            PIC S9(9) COMP.
           05  COMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-PORT-OF-LOADING       PIC X(5).
           05  COMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMB-FILLER          PIC X(22).
