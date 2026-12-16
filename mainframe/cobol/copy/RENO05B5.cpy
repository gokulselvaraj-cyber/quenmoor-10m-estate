      * ==================================================================
      * COPYBOOK : RENO05B5 - EMEA1OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO05B5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(16).
           05  RENO-LINE-COUNT            PIC S9(9) COMP.
           05  RENO-QUANTITY              PIC S9(9) COMP.
           05  RENO-CARGO-CLASS           PIC X(4).
           05  RENO-CREATED-TS            PIC X(26).
           05  RENO-SURVEYOR-REF          PIC X(12).
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-EFFECTIVE-DATE        PIC 9(8).
           05  RENO-EFFECTIVE-DATE-R REDEFINES RENO-EFFECTIVE-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-INSURED-NAME          PIC X(60).
           05  RENO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENO-FILLER          PIC X(33).
