      * ==================================================================
      * COPYBOOK : HOLR023Z - AMER REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR023Z.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLR-CURRENCY-CODE         PIC X(3).
           05  HOLR-SURVEYOR-REF          PIC X(12).
           05  HOLR-SETTLEMENT-DATE       PIC 9(8).
           05  HOLR-SETTLEMENT-DATE-R REDEFINES HOLR-SETTLEMENT-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-LINE-COUNT            PIC S9(9) COMP.
           05  HOLR-APPROVED-FLAG         PIC X.
           05  HOLR-CREATED-BY            PIC X(12).
           05  HOLR-CONTACT-EMAIL         PIC X(80).
           05  HOLR-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLR-CARGO-CLASS           PIC X(4).
           05  HOLR-VOYAGE-REF            PIC X(16).
           05  HOLR-FILLER          PIC X(39).
