      * ==================================================================
      * COPYBOOK : ENDP0145 - APAC PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0145.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-EXPIRY-DATE           PIC 9(8).
           05  ENDP-EXPIRY-DATE-R REDEFINES ENDP-EXPIRY-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDP-EFFECTIVE-DATE        PIC 9(8).
           05  ENDP-EFFECTIVE-DATE-R REDEFINES ENDP-EFFECTIVE-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-TREATY-REF            PIC X(12).
           05  ENDP-COUNTRY-CODE          PIC X(2).
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDP-FILLER          PIC X(21).
