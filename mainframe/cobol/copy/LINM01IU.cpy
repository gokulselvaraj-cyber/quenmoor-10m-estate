      * ==================================================================
      * COPYBOOK : LINM01IU - APAC MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM01IU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(10).
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINM-CREATED-BY            PIC X(12).
           05  LINM-REMARKS               PIC X(120).
           05  LINM-EFFECTIVE-DATE        PIC 9(8).
           05  LINM-EFFECTIVE-DATE-R REDEFINES LINM-EFFECTIVE-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINM-CURRENCY-CODE         PIC X(3).
           05  LINM-CARGO-CLASS           PIC X(4).
           05  LINM-LINE-COUNT            PIC S9(9) COMP.
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-UPDATED-TS            PIC X(26).
           05  LINM-VESSEL-NAME           PIC X(40).
           05  LINM-FILLER          PIC X(22).
