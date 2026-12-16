      * ==================================================================
      * COPYBOOK : WARM056B - EMEA1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM056B.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(16).
           05  WARM-APPROVED-FLAG         PIC X.
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARM-TREATY-REF            PIC X(12).
           05  WARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-VOYAGE-REF            PIC X(16).
           05  WARM-PORT-OF-DISCHARGE     PIC X(5).
           05  WARM-CANCELLED-FLAG        PIC X.
           05  WARM-SURVEYOR-REF          PIC X(12).
           05  WARM-PERIL-CODE            PIC X(4).
           05  WARM-FILLER          PIC X(27).
