      * ==================================================================
      * COPYBOOK : VESC02QP - NORDIC CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC02QP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-COUNTRY-CODE          PIC X(2).
           05  VESC-EXPIRY-DATE           PIC 9(8).
           05  VESC-EXPIRY-DATE-R REDEFINES VESC-EXPIRY-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-CARGO-CLASS           PIC X(4).
           05  VESC-INSURED-NAME          PIC X(60).
           05  VESC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESC-EFFECTIVE-DATE        PIC 9(8).
           05  VESC-EFFECTIVE-DATE-R REDEFINES VESC-EFFECTIVE-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-SURVEYOR-REF          PIC X(12).
           05  VESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESC-PORT-OF-DISCHARGE     PIC X(5).
           05  VESC-FILLER          PIC X(17).
