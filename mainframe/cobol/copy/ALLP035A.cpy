      * ==================================================================
      * COPYBOOK : ALLP035A - IBERIA PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP035A.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(16).
           05  ALLP-CANCELLED-FLAG        PIC X.
           05  ALLP-EXPIRY-DATE           PIC 9(8).
           05  ALLP-EXPIRY-DATE-R REDEFINES ALLP-EXPIRY-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-APPROVED-FLAG         PIC X.
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-PERIL-CODE            PIC X(4).
           05  ALLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLP-FILLER          PIC X(38).
