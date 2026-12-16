      * ==================================================================
      * COPYBOOK : MANM07XB - GULF1MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM07XB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-CARGO-CLASS           PIC X(4).
           05  MANM-SURVEYOR-REF          PIC X(12).
           05  MANM-PRIORITY              PIC S9(9) COMP.
           05  MANM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANM-LIEN-FLAG             PIC X.
           05  MANM-INSURED-NAME          PIC X(60).
           05  MANM-SETTLEMENT-DATE       PIC 9(8).
           05  MANM-SETTLEMENT-DATE-R REDEFINES MANM-SETTLEMENT-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANM-CREATED-BY            PIC X(12).
           05  MANM-FILLER          PIC X(39).
