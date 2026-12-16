      * ==================================================================
      * COPYBOOK : CLAF0731 - NORDIC1FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF0731.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-VESSEL-NAME           PIC X(40).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-EFFECTIVE-DATE        PIC 9(8).
           05  CLAF-EFFECTIVE-DATE-R REDEFINES CLAF-EFFECTIVE-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-LIEN-FLAG             PIC X.
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-FILLER          PIC X(29).
