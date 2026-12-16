      * ==================================================================
      * COPYBOOK : CANI0886 - GULF1INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI0886.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(10).
           05  CANI-PERIL-CODE            PIC X(4).
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANI-PORT-OF-LOADING       PIC X(5).
           05  CANI-CURRENCY-CODE         PIC X(3).
           05  CANI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANI-SURVEYOR-REF          PIC X(12).
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANI-COUNTRY-CODE          PIC X(2).
           05  CANI-INSURED-NAME          PIC X(60).
           05  CANI-FILLER          PIC X(22).
