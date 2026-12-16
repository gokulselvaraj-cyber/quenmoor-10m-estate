      * ==================================================================
      * COPYBOOK : COMB07XI - GULF1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB07XI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(10).
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-PRIORITY              PIC S9(9) COMP.
           05  COMB-PERIL-CODE            PIC X(4).
           05  COMB-SETTLEMENT-DATE       PIC 9(8).
           05  COMB-SETTLEMENT-DATE-R REDEFINES COMB-SETTLEMENT-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMB-VOYAGE-REF            PIC X(16).
           05  COMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-CREATED-BY            PIC X(12).
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-FILLER          PIC X(22).
