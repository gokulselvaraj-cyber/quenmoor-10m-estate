      * ==================================================================
      * COPYBOOK : AUDH009K - HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH009K.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(12).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-CREATED-TS            PIC X(26).
           05  AUDH-VOYAGE-REF            PIC X(16).
           05  AUDH-SETTLEMENT-DATE       PIC 9(8).
           05  AUDH-SETTLEMENT-DATE-R REDEFINES AUDH-SETTLEMENT-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-VESSEL-NAME           PIC X(40).
           05  AUDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDH-FILLER          PIC X(24).
