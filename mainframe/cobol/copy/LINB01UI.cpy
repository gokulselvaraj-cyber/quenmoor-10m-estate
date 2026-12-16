      * ==================================================================
      * COPYBOOK : LINB01UI - AMER BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB01UI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(16).
           05  LINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINB-CANCELLED-FLAG        PIC X.
           05  LINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINB-CARGO-CLASS           PIC X(4).
           05  LINB-EXPIRY-DATE           PIC 9(8).
           05  LINB-EXPIRY-DATE-R REDEFINES LINB-EXPIRY-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-LIEN-FLAG             PIC X.
           05  LINB-SURVEYOR-REF          PIC X(12).
           05  LINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-FILLER          PIC X(34).
