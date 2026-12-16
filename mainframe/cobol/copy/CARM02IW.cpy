      * ==================================================================
      * COPYBOOK : CARM02IW - NORDIC MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM02IW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-STATUS-CODE           PIC X(3).
           05  CARM-TREATY-REF            PIC X(12).
           05  CARM-SURVEYOR-REF          PIC X(12).
           05  CARM-VESSEL-NAME           PIC X(40).
           05  CARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARM-CREATED-TS            PIC X(26).
           05  CARM-FILLER          PIC X(24).
