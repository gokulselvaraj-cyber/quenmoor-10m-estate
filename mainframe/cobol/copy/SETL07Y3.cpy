      * ==================================================================
      * COPYBOOK : SETL07Y3 - GULF1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL07Y3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(16).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-VESSEL-NAME           PIC X(40).
           05  SETL-CREATED-BY            PIC X(12).
           05  SETL-LINE-COUNT            PIC S9(9) COMP.
           05  SETL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETL-EXPIRY-DATE           PIC 9(8).
           05  SETL-EXPIRY-DATE-R REDEFINES SETL-EXPIRY-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETL-CONTACT-EMAIL         PIC X(80).
           05  SETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETL-CANCELLED-FLAG        PIC X.
           05  SETL-FILLER          PIC X(19).
