      * ==================================================================
      * COPYBOOK : SALF0169 - APAC FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF0169.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(10).
           05  SALF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALF-VOYAGE-REF            PIC X(16).
           05  SALF-PERIL-CODE            PIC X(4).
           05  SALF-STATUS-CODE           PIC X(3).
           05  SALF-TREATY-REF            PIC X(12).
           05  SALF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALF-FILLER          PIC X(25).
