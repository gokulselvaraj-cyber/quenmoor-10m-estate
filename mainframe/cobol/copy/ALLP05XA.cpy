      * ==================================================================
      * COPYBOOK : ALLP05XA - APAC1PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP05XA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(12).
           05  ALLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLP-CREATED-BY            PIC X(12).
           05  ALLP-REMARKS               PIC X(120).
           05  ALLP-QUANTITY              PIC S9(9) COMP.
           05  ALLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLP-PORT-OF-LOADING       PIC X(5).
           05  ALLP-EFFECTIVE-DATE        PIC 9(8).
           05  ALLP-EFFECTIVE-DATE-R REDEFINES ALLP-EFFECTIVE-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-SURVEYOR-REF          PIC X(12).
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-FILLER          PIC X(38).
