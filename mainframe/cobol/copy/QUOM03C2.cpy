      * ==================================================================
      * COPYBOOK : QUOM03C2 - GULF MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM03C2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(12).
           05  QUOM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOM-STATUS-CODE           PIC X(3).
           05  QUOM-SETTLEMENT-DATE       PIC 9(8).
           05  QUOM-SETTLEMENT-DATE-R REDEFINES QUOM-SETTLEMENT-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-QUANTITY              PIC S9(9) COMP.
           05  QUOM-VESSEL-NAME           PIC X(40).
           05  QUOM-LINE-COUNT            PIC S9(9) COMP.
           05  QUOM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOM-FILLER          PIC X(18).
