      * ==================================================================
      * COPYBOOK : HOLM069Z - AMER1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM069Z.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(12).
           05  HOLM-UPDATED-TS            PIC X(26).
           05  HOLM-PERIL-CODE            PIC X(4).
           05  HOLM-LIEN-FLAG             PIC X.
           05  HOLM-VESSEL-NAME           PIC X(40).
           05  HOLM-CONTACT-EMAIL         PIC X(80).
           05  HOLM-INSURED-NAME          PIC X(60).
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-CREATED-BY            PIC X(12).
           05  HOLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLM-SETTLEMENT-DATE       PIC 9(8).
           05  HOLM-SETTLEMENT-DATE-R REDEFINES HOLM-SETTLEMENT-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-FILLER          PIC X(39).
