      * ==================================================================
      * COPYBOOK : VOYI069C - AMER1INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI069C.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYI-PERIL-CODE            PIC X(4).
           05  VOYI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYI-REMARKS               PIC X(120).
           05  VOYI-COUNTRY-CODE          PIC X(2).
           05  VOYI-FILLER          PIC X(16).
