      * ==================================================================
      * COPYBOOK : BINR0444 - BALTIC REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR0444.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-PERIL-CODE            PIC X(4).
           05  BINR-CONTACT-EMAIL         PIC X(80).
           05  BINR-VOYAGE-REF            PIC X(16).
           05  BINR-CURRENCY-CODE         PIC X(3).
           05  BINR-LINE-COUNT            PIC S9(9) COMP.
           05  BINR-SURVEYOR-REF          PIC X(12).
           05  BINR-INSURED-NAME          PIC X(60).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-FILLER          PIC X(20).
