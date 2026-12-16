      * ==================================================================
      * COPYBOOK : ADJP01U2 - AMER PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP01U2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-PORT-OF-LOADING       PIC X(5).
           05  ADJP-CREATED-BY            PIC X(12).
           05  ADJP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-QUANTITY              PIC S9(9) COMP.
           05  ADJP-CANCELLED-FLAG        PIC X.
           05  ADJP-EFFECTIVE-DATE        PIC 9(8).
           05  ADJP-EFFECTIVE-DATE-R REDEFINES ADJP-EFFECTIVE-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-COUNTRY-CODE          PIC X(2).
           05  ADJP-FILLER          PIC X(18).
