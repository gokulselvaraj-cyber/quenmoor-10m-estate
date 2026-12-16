      * ==================================================================
      * COPYBOOK : DEPF052L - EMEA1FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF052L.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(10).
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPF-PORT-OF-LOADING       PIC X(5).
           05  DEPF-LIEN-FLAG             PIC X.
           05  DEPF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPF-SETTLEMENT-DATE       PIC 9(8).
           05  DEPF-SETTLEMENT-DATE-R REDEFINES DEPF-SETTLEMENT-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-LINE-COUNT            PIC S9(9) COMP.
           05  DEPF-CANCELLED-FLAG        PIC X.
           05  DEPF-FILLER          PIC X(37).
