      * ==================================================================
      * COPYBOOK : ALLM03KA - GULF MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM03KA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(16).
           05  ALLM-EXPIRY-DATE           PIC 9(8).
           05  ALLM-EXPIRY-DATE-R REDEFINES ALLM-EXPIRY-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLM-EFFECTIVE-DATE        PIC 9(8).
           05  ALLM-EFFECTIVE-DATE-R REDEFINES ALLM-EFFECTIVE-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-REMARKS               PIC X(120).
           05  ALLM-CONTACT-EMAIL         PIC X(80).
           05  ALLM-CREATED-TS            PIC X(26).
           05  ALLM-STATUS-CODE           PIC X(3).
           05  ALLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLM-FILLER          PIC X(26).
