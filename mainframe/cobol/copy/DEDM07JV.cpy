      * ==================================================================
      * COPYBOOK : DEDM07JV - IBERIA1MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM07JV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(16).
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-PERIL-CODE            PIC X(4).
           05  DEDM-VESSEL-NAME           PIC X(40).
           05  DEDM-PRIORITY              PIC S9(9) COMP.
           05  DEDM-APPROVED-FLAG         PIC X.
           05  DEDM-EFFECTIVE-DATE        PIC 9(8).
           05  DEDM-EFFECTIVE-DATE-R REDEFINES DEDM-EFFECTIVE-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-CARGO-CLASS           PIC X(4).
           05  DEDM-FILLER          PIC X(35).
