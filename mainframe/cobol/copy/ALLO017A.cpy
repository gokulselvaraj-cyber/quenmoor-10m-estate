      * ==================================================================
      * COPYBOOK : ALLO017A - APAC OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO017A.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(12).
           05  ALLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-COUNTRY-CODE          PIC X(2).
           05  ALLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLO-VESSEL-NAME           PIC X(40).
           05  ALLO-STATUS-CODE           PIC X(3).
           05  ALLO-CURRENCY-CODE         PIC X(3).
           05  ALLO-FILLER          PIC X(38).
