      * ==================================================================
      * COPYBOOK : EXCL07YF - GULF1LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL07YF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-COUNTRY-CODE          PIC X(2).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-INSURED-NAME          PIC X(60).
           05  EXCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-UPDATED-TS            PIC X(26).
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-FILLER          PIC X(31).
