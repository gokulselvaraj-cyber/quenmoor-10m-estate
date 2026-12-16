      * ==================================================================
      * COPYBOOK : QUOM04G2 - LEVANT MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM04G2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(10).
           05  QUOM-COUNTRY-CODE          PIC X(2).
           05  QUOM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOM-TREATY-REF            PIC X(12).
           05  QUOM-EXPIRY-DATE           PIC 9(8).
           05  QUOM-EXPIRY-DATE-R REDEFINES QUOM-EXPIRY-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOM-PERIL-CODE            PIC X(4).
           05  QUOM-LINE-COUNT            PIC S9(9) COMP.
           05  QUOM-REMARKS               PIC X(120).
           05  QUOM-APPROVED-FLAG         PIC X.
           05  QUOM-FILLER          PIC X(18).
