      * ==================================================================
      * COPYBOOK : QUOP07D2 - IBERIA1PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP07D2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-CURRENCY-CODE         PIC X(3).
           05  QUOP-BROKER-REF            PIC X(14).
           05  QUOP-LINE-COUNT            PIC S9(9) COMP.
           05  QUOP-EXPIRY-DATE           PIC 9(8).
           05  QUOP-EXPIRY-DATE-R REDEFINES QUOP-EXPIRY-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-CANCELLED-FLAG        PIC X.
           05  QUOP-SETTLEMENT-DATE       PIC 9(8).
           05  QUOP-SETTLEMENT-DATE-R REDEFINES QUOP-SETTLEMENT-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-FILLER          PIC X(30).
