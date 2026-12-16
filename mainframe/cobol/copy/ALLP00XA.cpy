      * ==================================================================
      * COPYBOOK : ALLP00XA - EMEA PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP00XA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-QUANTITY              PIC S9(9) COMP.
           05  ALLP-CREATED-TS            PIC X(26).
           05  ALLP-SURVEYOR-REF          PIC X(12).
           05  ALLP-EFFECTIVE-DATE        PIC 9(8).
           05  ALLP-EFFECTIVE-DATE-R REDEFINES ALLP-EFFECTIVE-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-TREATY-REF            PIC X(12).
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLP-SETTLEMENT-DATE       PIC 9(8).
           05  ALLP-SETTLEMENT-DATE-R REDEFINES ALLP-SETTLEMENT-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-PORT-OF-LOADING       PIC X(5).
           05  ALLP-UPDATED-TS            PIC X(26).
           05  ALLP-FILLER          PIC X(38).
