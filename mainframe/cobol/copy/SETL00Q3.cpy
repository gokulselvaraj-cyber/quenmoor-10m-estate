      * ==================================================================
      * COPYBOOK : SETL00Q3 - EMEA LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL00Q3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-QUANTITY              PIC S9(9) COMP.
           05  SETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETL-COUNTRY-CODE          PIC X(2).
           05  SETL-INSURED-NAME          PIC X(60).
           05  SETL-CURRENCY-CODE         PIC X(3).
           05  SETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETL-PERIL-CODE            PIC X(4).
           05  SETL-REMARKS               PIC X(120).
           05  SETL-LIEN-FLAG             PIC X.
           05  SETL-FILLER          PIC X(19).
