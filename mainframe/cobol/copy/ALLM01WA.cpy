      * ==================================================================
      * COPYBOOK : ALLM01WA - AMER MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM01WA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(10).
           05  ALLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLM-CREATED-BY            PIC X(12).
           05  ALLM-PRIORITY              PIC S9(9) COMP.
           05  ALLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-BROKER-REF            PIC X(14).
           05  ALLM-REMARKS               PIC X(120).
           05  ALLM-TREATY-REF            PIC X(12).
           05  ALLM-FILLER          PIC X(26).
