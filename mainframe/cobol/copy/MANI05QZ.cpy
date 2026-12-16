      * ==================================================================
      * COPYBOOK : MANI05QZ - APAC1INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI05QZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(16).
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-PERIL-CODE            PIC X(4).
           05  MANI-CANCELLED-FLAG        PIC X.
           05  MANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANI-PORT-OF-LOADING       PIC X(5).
           05  MANI-FILLER          PIC X(27).
