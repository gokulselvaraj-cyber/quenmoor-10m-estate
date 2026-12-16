      * ==================================================================
      * COPYBOOK : BINR0584 - EMEA1REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR0584.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(10).
           05  BINR-PRIORITY              PIC S9(9) COMP.
           05  BINR-VESSEL-NAME           PIC X(40).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-PORT-OF-LOADING       PIC X(5).
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-BROKER-REF            PIC X(14).
           05  BINR-SETTLEMENT-DATE       PIC 9(8).
           05  BINR-SETTLEMENT-DATE-R REDEFINES BINR-SETTLEMENT-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-LIEN-FLAG             PIC X.
           05  BINR-FILLER          PIC X(20).
