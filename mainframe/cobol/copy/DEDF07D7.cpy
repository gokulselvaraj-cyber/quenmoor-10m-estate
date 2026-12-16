      * ==================================================================
      * COPYBOOK : DEDF07D7 - IBERIA1FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF07D7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-SURVEYOR-REF          PIC X(12).
           05  DEDF-PRIORITY              PIC S9(9) COMP.
           05  DEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDF-LIEN-FLAG             PIC X.
           05  DEDF-CONTACT-EMAIL         PIC X(80).
           05  DEDF-APPROVED-FLAG         PIC X.
           05  DEDF-UPDATED-TS            PIC X(26).
           05  DEDF-PERIL-CODE            PIC X(4).
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-SETTLEMENT-DATE       PIC 9(8).
           05  DEDF-SETTLEMENT-DATE-R REDEFINES DEDF-SETTLEMENT-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-FILLER          PIC X(35).
