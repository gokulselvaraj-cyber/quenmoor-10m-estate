      * ==================================================================
      * COPYBOOK : QUOP0692 - AMER1PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP0692.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-LINE-COUNT            PIC S9(9) COMP.
           05  QUOP-CREATED-TS            PIC X(26).
           05  QUOP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOP-PERIL-CODE            PIC X(4).
           05  QUOP-FILLER          PIC X(30).
