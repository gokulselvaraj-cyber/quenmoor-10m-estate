      * ==================================================================
      * COPYBOOK : INSP02AS - NORDIC PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP02AS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-CREATED-BY            PIC X(12).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-FILLER          PIC X(20).
