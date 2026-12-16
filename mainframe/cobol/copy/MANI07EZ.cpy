      * ==================================================================
      * COPYBOOK : MANI07EZ - IBERIA1INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI07EZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(12).
           05  MANI-PERIL-CODE            PIC X(4).
           05  MANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANI-INSURED-NAME          PIC X(60).
           05  MANI-APPROVED-FLAG         PIC X.
           05  MANI-REMARKS               PIC X(120).
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-CANCELLED-FLAG        PIC X.
           05  MANI-FILLER          PIC X(27).
