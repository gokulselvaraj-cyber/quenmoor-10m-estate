      * ==================================================================
      * COPYBOOK : COMB07DI - IBERIA1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB07DI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(10).
           05  COMB-PERIL-CODE            PIC X(4).
           05  COMB-CREATED-BY            PIC X(12).
           05  COMB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMB-SURVEYOR-REF          PIC X(12).
           05  COMB-STATUS-CODE           PIC X(3).
           05  COMB-LINE-COUNT            PIC S9(9) COMP.
           05  COMB-TREATY-REF            PIC X(12).
           05  COMB-CREATED-TS            PIC X(26).
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-FILLER          PIC X(22).
