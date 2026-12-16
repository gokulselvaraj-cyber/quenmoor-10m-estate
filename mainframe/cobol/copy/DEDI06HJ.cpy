      * ==================================================================
      * COPYBOOK : DEDI06HJ - AMER1INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI06HJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(10).
           05  DEDI-PORT-OF-LOADING       PIC X(5).
           05  DEDI-PRIORITY              PIC S9(9) COMP.
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-CREATED-TS            PIC X(26).
           05  DEDI-SETTLEMENT-DATE       PIC 9(8).
           05  DEDI-SETTLEMENT-DATE-R REDEFINES DEDI-SETTLEMENT-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-BROKER-REF            PIC X(14).
           05  DEDI-PERIL-CODE            PIC X(4).
           05  DEDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDI-CREATED-BY            PIC X(12).
           05  DEDI-FILLER          PIC X(23).
