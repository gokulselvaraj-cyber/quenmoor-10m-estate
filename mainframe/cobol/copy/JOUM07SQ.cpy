      * ==================================================================
      * COPYBOOK : JOUM07SQ - GULF1MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM07SQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(16).
           05  JOUM-PRIORITY              PIC S9(9) COMP.
           05  JOUM-APPROVED-FLAG         PIC X.
           05  JOUM-PERIL-CODE            PIC X(4).
           05  JOUM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUM-SURVEYOR-REF          PIC X(12).
           05  JOUM-VOYAGE-REF            PIC X(16).
           05  JOUM-FILLER          PIC X(18).
