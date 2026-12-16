      * ==================================================================
      * COPYBOOK : ALLM04OA - LEVANT MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM04OA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(10).
           05  ALLM-CURRENCY-CODE         PIC X(3).
           05  ALLM-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLM-APPROVED-FLAG         PIC X.
           05  ALLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLM-TREATY-REF            PIC X(12).
           05  ALLM-VESSEL-NAME           PIC X(40).
           05  ALLM-CARGO-CLASS           PIC X(4).
           05  ALLM-SURVEYOR-REF          PIC X(12).
           05  ALLM-FILLER          PIC X(26).
