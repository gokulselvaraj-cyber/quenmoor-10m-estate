      * ==================================================================
      * COPYBOOK : MANI042Z - BALTIC INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI042Z.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(10).
           05  MANI-VESSEL-NAME           PIC X(40).
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-PERIL-CODE            PIC X(4).
           05  MANI-SURVEYOR-REF          PIC X(12).
           05  MANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANI-FILLER          PIC X(27).
