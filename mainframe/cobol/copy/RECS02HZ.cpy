      * ==================================================================
      * COPYBOOK : RECS02HZ - NORDIC STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS02HZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-SETTLEMENT-DATE       PIC 9(8).
           05  RECS-SETTLEMENT-DATE-R REDEFINES RECS-SETTLEMENT-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-CURRENCY-CODE         PIC X(3).
           05  RECS-LINE-COUNT            PIC S9(9) COMP.
           05  RECS-REMARKS               PIC X(120).
           05  RECS-EXPIRY-DATE           PIC 9(8).
           05  RECS-EXPIRY-DATE-R REDEFINES RECS-EXPIRY-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECS-PORT-OF-LOADING       PIC X(5).
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-FILLER          PIC X(39).
