      * ==================================================================
      * COPYBOOK : ALLP071A - NORDIC1PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP071A.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-EXPIRY-DATE           PIC 9(8).
           05  ALLP-EXPIRY-DATE-R REDEFINES ALLP-EXPIRY-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-TREATY-REF            PIC X(12).
           05  ALLP-APPROVED-FLAG         PIC X.
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLP-BROKER-REF            PIC X(14).
           05  ALLP-FILLER          PIC X(38).
