      * ==================================================================
      * COPYBOOK : RESF01TJ - AMER FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF01TJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-EXPIRY-DATE           PIC 9(8).
           05  RESF-EXPIRY-DATE-R REDEFINES RESF-EXPIRY-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-SETTLEMENT-DATE       PIC 9(8).
           05  RESF-SETTLEMENT-DATE-R REDEFINES RESF-SETTLEMENT-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-QUANTITY              PIC S9(9) COMP.
           05  RESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESF-LINE-COUNT            PIC S9(9) COMP.
           05  RESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESF-FILLER          PIC X(23).
