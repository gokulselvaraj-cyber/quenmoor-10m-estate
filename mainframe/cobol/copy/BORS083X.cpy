      * ==================================================================
      * COPYBOOK : BORS083X - GULF1STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS083X.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(12).
           05  BORS-COUNTRY-CODE          PIC X(2).
           05  BORS-PERIL-CODE            PIC X(4).
           05  BORS-CURRENCY-CODE         PIC X(3).
           05  BORS-INSURED-NAME          PIC X(60).
           05  BORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-PRIORITY              PIC S9(9) COMP.
           05  BORS-FILLER          PIC X(37).
