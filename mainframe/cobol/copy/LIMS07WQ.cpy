      * ==================================================================
      * COPYBOOK : LIMS07WQ - GULF1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS07WQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(10).
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMS-VOYAGE-REF            PIC X(16).
           05  LIMS-UPDATED-TS            PIC X(26).
           05  LIMS-EFFECTIVE-DATE        PIC 9(8).
           05  LIMS-EFFECTIVE-DATE-R REDEFINES LIMS-EFFECTIVE-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-CREATED-BY            PIC X(12).
           05  LIMS-INSURED-NAME          PIC X(60).
           05  LIMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMS-VESSEL-NAME           PIC X(40).
           05  LIMS-FILLER          PIC X(18).
