      * ==================================================================
      * COPYBOOK : RENO00V5 - EMEA OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO00V5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(10).
           05  RENO-SURVEYOR-REF          PIC X(12).
           05  RENO-TREATY-REF            PIC X(12).
           05  RENO-EFFECTIVE-DATE        PIC 9(8).
           05  RENO-EFFECTIVE-DATE-R REDEFINES RENO-EFFECTIVE-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-INSURED-NAME          PIC X(60).
           05  RENO-REMARKS               PIC X(120).
           05  RENO-SETTLEMENT-DATE       PIC 9(8).
           05  RENO-SETTLEMENT-DATE-R REDEFINES RENO-SETTLEMENT-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-APPROVED-FLAG         PIC X.
           05  RENO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENO-BROKER-REF            PIC X(14).
           05  RENO-LINE-COUNT            PIC S9(9) COMP.
           05  RENO-FILLER          PIC X(33).
