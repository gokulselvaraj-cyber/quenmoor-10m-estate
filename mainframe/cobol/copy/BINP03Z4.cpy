      * ==================================================================
      * COPYBOOK : BINP03Z4 - BALTIC PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP03Z4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(16).
           05  BINP-PORT-OF-LOADING       PIC X(5).
           05  BINP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINP-LINE-COUNT            PIC S9(9) COMP.
           05  BINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINP-REMARKS               PIC X(120).
           05  BINP-EXPIRY-DATE           PIC 9(8).
           05  BINP-EXPIRY-DATE-R REDEFINES BINP-EXPIRY-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINP-PORT-OF-DISCHARGE     PIC X(5).
           05  BINP-LIEN-FLAG             PIC X.
           05  BINP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINP-FILLER          PIC X(32).
