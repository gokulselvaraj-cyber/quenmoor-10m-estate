      * ==================================================================
      * COPYBOOK : DEDS0377 - IBERIA STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS0377.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(16).
           05  DEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDS-LINE-COUNT            PIC S9(9) COMP.
           05  DEDS-STATUS-CODE           PIC X(3).
           05  DEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-INSURED-NAME          PIC X(60).
           05  DEDS-UPDATED-TS            PIC X(26).
           05  DEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDS-PORT-OF-LOADING       PIC X(5).
           05  DEDS-CREATED-TS            PIC X(26).
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-FILLER          PIC X(35).
