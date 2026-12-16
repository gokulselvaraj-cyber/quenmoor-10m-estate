      * ==================================================================
      * COPYBOOK : ENDH049H - BALTIC HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH049H.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(10).
           05  ENDH-CREATED-TS            PIC X(26).
           05  ENDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-EFFECTIVE-DATE        PIC 9(8).
           05  ENDH-EFFECTIVE-DATE-R REDEFINES ENDH-EFFECTIVE-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-SETTLEMENT-DATE       PIC 9(8).
           05  ENDH-SETTLEMENT-DATE-R REDEFINES ENDH-SETTLEMENT-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-LINE-COUNT            PIC S9(9) COMP.
           05  ENDH-FILLER          PIC X(21).
