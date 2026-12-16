      * ==================================================================
      * COPYBOOK : DEDP00GV - PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP00GV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(16).
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDP-VESSEL-NAME           PIC X(40).
           05  DEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDP-QUANTITY              PIC S9(9) COMP.
           05  DEDP-CREATED-BY            PIC X(12).
           05  DEDP-CREATED-TS            PIC X(26).
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-PERIL-CODE            PIC X(4).
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-LINE-COUNT            PIC S9(9) COMP.
           05  DEDP-PRIORITY              PIC S9(9) COMP.
           05  DEDP-FILLER          PIC X(23).
