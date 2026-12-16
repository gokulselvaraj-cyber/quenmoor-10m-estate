      * ==================================================================
      * COPYBOOK : CANL03D6 - GULF LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL03D6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(10).
           05  CANL-INSURED-NAME          PIC X(60).
           05  CANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANL-CURRENCY-CODE         PIC X(3).
           05  CANL-BROKER-REF            PIC X(14).
           05  CANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANL-EFFECTIVE-DATE        PIC 9(8).
           05  CANL-EFFECTIVE-DATE-R REDEFINES CANL-EFFECTIVE-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-PRIORITY              PIC S9(9) COMP.
           05  CANL-LIEN-FLAG             PIC X.
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-CONTACT-EMAIL         PIC X(80).
           05  CANL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANL-CARGO-CLASS           PIC X(4).
           05  CANL-FILLER          PIC X(34).
