      * ==================================================================
      * COPYBOOK : RATI0274 - AMER INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI0274.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(10).
           05  RATI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATI-STATUS-CODE           PIC X(3).
           05  RATI-CONTACT-EMAIL         PIC X(80).
           05  RATI-REMARKS               PIC X(120).
           05  RATI-EFFECTIVE-DATE        PIC 9(8).
           05  RATI-EFFECTIVE-DATE-R REDEFINES RATI-EFFECTIVE-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-SETTLEMENT-DATE       PIC 9(8).
           05  RATI-SETTLEMENT-DATE-R REDEFINES RATI-SETTLEMENT-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-CREATED-TS            PIC X(26).
           05  RATI-FILLER          PIC X(32).
