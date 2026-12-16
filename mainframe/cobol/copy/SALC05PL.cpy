      * ==================================================================
      * COPYBOOK : SALC05PL - APAC1CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC05PL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(16).
           05  SALC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALC-PORT-OF-DISCHARGE     PIC X(5).
           05  SALC-CANCELLED-FLAG        PIC X.
           05  SALC-EXPIRY-DATE           PIC 9(8).
           05  SALC-EXPIRY-DATE-R REDEFINES SALC-EXPIRY-DATE.
               10  SALC-YYYY  PIC 9(4).
               10  SALC-MM    PIC 99.
               10  SALC-DD    PIC 99.
           05  SALC-CONTACT-EMAIL         PIC X(80).
           05  SALC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALC-SETTLEMENT-DATE       PIC 9(8).
           05  SALC-SETTLEMENT-DATE-R REDEFINES SALC-SETTLEMENT-DATE.
               10  SALC-YYYY  PIC 9(4).
               10  SALC-MM    PIC 99.
               10  SALC-DD    PIC 99.
           05  SALC-APPROVED-FLAG         PIC X.
           05  SALC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALC-FILLER          PIC X(25).
