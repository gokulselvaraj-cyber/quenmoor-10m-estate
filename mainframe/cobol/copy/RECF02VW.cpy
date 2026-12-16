      * ==================================================================
      * COPYBOOK : RECF02VW - IBERIA FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF02VW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(10).
           05  RECF-SETTLEMENT-DATE       PIC 9(8).
           05  RECF-SETTLEMENT-DATE-R REDEFINES RECF-SETTLEMENT-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-CARGO-CLASS           PIC X(4).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECF-CONTACT-EMAIL         PIC X(80).
           05  RECF-FILLER          PIC X(36).
