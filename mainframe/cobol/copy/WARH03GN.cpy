      * ==================================================================
      * COPYBOOK : WARH03GN - GULF HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH03GN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(16).
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-VOYAGE-REF            PIC X(16).
           05  WARH-CREATED-BY            PIC X(12).
           05  WARH-CREATED-TS            PIC X(26).
           05  WARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARH-UPDATED-TS            PIC X(26).
           05  WARH-QUANTITY              PIC S9(9) COMP.
           05  WARH-APPROVED-FLAG         PIC X.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-EFFECTIVE-DATE        PIC 9(8).
           05  WARH-EFFECTIVE-DATE-R REDEFINES WARH-EFFECTIVE-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-FILLER          PIC X(39).
