      * ==================================================================
      * COPYBOOK : DEDP04WV - LEVANT PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP04WV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-APPROVED-FLAG         PIC X.
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDP-LIEN-FLAG             PIC X.
           05  DEDP-PERIL-CODE            PIC X(4).
           05  DEDP-FILLER          PIC X(23).
