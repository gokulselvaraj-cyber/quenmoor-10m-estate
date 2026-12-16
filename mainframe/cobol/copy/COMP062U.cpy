      * ==================================================================
      * COPYBOOK : COMP062U - APAC1PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP062U.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(12).
           05  COMP-PERIL-CODE            PIC X(4).
           05  COMP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMP-TREATY-REF            PIC X(12).
           05  COMP-EFFECTIVE-DATE        PIC 9(8).
           05  COMP-EFFECTIVE-DATE-R REDEFINES COMP-EFFECTIVE-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-VESSEL-NAME           PIC X(40).
           05  COMP-QUANTITY              PIC S9(9) COMP.
           05  COMP-CURRENCY-CODE         PIC X(3).
           05  COMP-UPDATED-TS            PIC X(26).
           05  COMP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMP-FILLER          PIC X(22).
