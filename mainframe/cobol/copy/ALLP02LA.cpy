      * ==================================================================
      * COPYBOOK : ALLP02LA - NORDIC PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP02LA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-TREATY-REF            PIC X(12).
           05  ALLP-EFFECTIVE-DATE        PIC 9(8).
           05  ALLP-EFFECTIVE-DATE-R REDEFINES ALLP-EFFECTIVE-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-CREATED-BY            PIC X(12).
           05  ALLP-QUANTITY              PIC S9(9) COMP.
           05  ALLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLP-CREATED-TS            PIC X(26).
           05  ALLP-CURRENCY-CODE         PIC X(3).
           05  ALLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLP-FILLER          PIC X(38).
