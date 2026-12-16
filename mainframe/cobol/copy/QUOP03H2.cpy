      * ==================================================================
      * COPYBOOK : QUOP03H2 - GULF PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP03H2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(10).
           05  QUOP-LINE-COUNT            PIC S9(9) COMP.
           05  QUOP-SETTLEMENT-DATE       PIC 9(8).
           05  QUOP-SETTLEMENT-DATE-R REDEFINES QUOP-SETTLEMENT-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-APPROVED-FLAG         PIC X.
           05  QUOP-UPDATED-TS            PIC X(26).
           05  QUOP-VESSEL-NAME           PIC X(40).
           05  QUOP-LIEN-FLAG             PIC X.
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-FILLER          PIC X(30).
