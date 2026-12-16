      * ==================================================================
      * COPYBOOK : INSF03N4 - GULF FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF03N4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-FILLER          PIC X(32).
