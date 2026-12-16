      * ==================================================================
      * COPYBOOK : STAR077X - NORDIC1REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR077X.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(16).
           05  STAR-PERIL-CODE            PIC X(4).
           05  STAR-LIEN-FLAG             PIC X.
           05  STAR-SETTLEMENT-DATE       PIC 9(8).
           05  STAR-SETTLEMENT-DATE-R REDEFINES STAR-SETTLEMENT-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-PORT-OF-DISCHARGE     PIC X(5).
           05  STAR-STATUS-CODE           PIC X(3).
           05  STAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAR-LINE-COUNT            PIC S9(9) COMP.
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
