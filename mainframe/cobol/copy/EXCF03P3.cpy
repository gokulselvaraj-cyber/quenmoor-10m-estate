      * ==================================================================
      * COPYBOOK : EXCF03P3 - GULF FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF03P3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-REMARKS               PIC X(120).
           05  EXCF-PERIL-CODE            PIC X(4).
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-SETTLEMENT-DATE       PIC 9(8).
           05  EXCF-SETTLEMENT-DATE-R REDEFINES EXCF-SETTLEMENT-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-FILLER          PIC X(31).
