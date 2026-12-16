      * ==================================================================
      * COPYBOOK : PREO05AH - EMEA1OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO05AH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(10).
           05  PREO-EFFECTIVE-DATE        PIC 9(8).
           05  PREO-EFFECTIVE-DATE-R REDEFINES PREO-EFFECTIVE-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-APPROVED-FLAG         PIC X.
           05  PREO-CARGO-CLASS           PIC X(4).
           05  PREO-SETTLEMENT-DATE       PIC 9(8).
           05  PREO-SETTLEMENT-DATE-R REDEFINES PREO-SETTLEMENT-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-LIEN-FLAG             PIC X.
           05  PREO-CANCELLED-FLAG        PIC X.
           05  PREO-PRIORITY              PIC S9(9) COMP.
           05  PREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREO-SURVEYOR-REF          PIC X(12).
           05  PREO-FILLER          PIC X(33).
