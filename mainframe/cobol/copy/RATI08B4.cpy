      * ==================================================================
      * COPYBOOK : RATI08B4 - GULF1INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI08B4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(16).
           05  RATI-CREATED-TS            PIC X(26).
           05  RATI-EFFECTIVE-DATE        PIC 9(8).
           05  RATI-EFFECTIVE-DATE-R REDEFINES RATI-EFFECTIVE-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-SURVEYOR-REF          PIC X(12).
           05  RATI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATI-REMARKS               PIC X(120).
           05  RATI-FILLER          PIC X(32).
