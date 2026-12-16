      * ==================================================================
      * COPYBOOK : HOLP03MZ - GULF PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP03MZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(10).
           05  HOLP-VOYAGE-REF            PIC X(16).
           05  HOLP-STATUS-CODE           PIC X(3).
           05  HOLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-LINE-COUNT            PIC S9(9) COMP.
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-SETTLEMENT-DATE       PIC 9(8).
           05  HOLP-SETTLEMENT-DATE-R REDEFINES HOLP-SETTLEMENT-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-FILLER          PIC X(27).
