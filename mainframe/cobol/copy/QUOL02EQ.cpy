      * ==================================================================
      * COPYBOOK : QUOL02EQ - NORDIC LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL02EQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-LINE-COUNT            PIC S9(9) COMP.
           05  QUOL-SETTLEMENT-DATE       PIC 9(8).
           05  QUOL-SETTLEMENT-DATE-R REDEFINES QUOL-SETTLEMENT-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-STATUS-CODE           PIC X(3).
           05  QUOL-QUANTITY              PIC S9(9) COMP.
           05  QUOL-BROKER-REF            PIC X(14).
           05  QUOL-APPROVED-FLAG         PIC X.
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-FILLER          PIC X(18).
