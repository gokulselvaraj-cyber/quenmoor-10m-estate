      * ==================================================================
      * COPYBOOK : EXCS04J3 - LEVANT STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS04J3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(12).
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCS-CREATED-BY            PIC X(12).
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-EFFECTIVE-DATE        PIC 9(8).
           05  EXCS-EFFECTIVE-DATE-R REDEFINES EXCS-EFFECTIVE-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-FILLER          PIC X(31).
