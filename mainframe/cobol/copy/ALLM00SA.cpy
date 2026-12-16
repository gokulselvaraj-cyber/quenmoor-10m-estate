      * ==================================================================
      * COPYBOOK : ALLM00SA - EMEA MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM00SA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(12).
           05  ALLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLM-VESSEL-NAME           PIC X(40).
           05  ALLM-BROKER-REF            PIC X(14).
           05  ALLM-TREATY-REF            PIC X(12).
           05  ALLM-CANCELLED-FLAG        PIC X.
           05  ALLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLM-CARGO-CLASS           PIC X(4).
           05  ALLM-APPROVED-FLAG         PIC X.
           05  ALLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLM-FILLER          PIC X(26).
