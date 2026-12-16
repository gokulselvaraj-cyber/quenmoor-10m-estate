      * ==================================================================
      * COPYBOOK : BINR02G4 - NORDIC REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR02G4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(12).
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-CONTACT-EMAIL         PIC X(80).
           05  BINR-VOYAGE-REF            PIC X(16).
           05  BINR-EXPIRY-DATE           PIC 9(8).
           05  BINR-EXPIRY-DATE-R REDEFINES BINR-EXPIRY-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-SETTLEMENT-DATE       PIC 9(8).
           05  BINR-SETTLEMENT-DATE-R REDEFINES BINR-SETTLEMENT-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-PORT-OF-LOADING       PIC X(5).
           05  BINR-BROKER-REF            PIC X(14).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-SURVEYOR-REF          PIC X(12).
           05  BINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINR-FILLER          PIC X(20).
