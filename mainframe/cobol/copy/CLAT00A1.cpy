      * ==================================================================
      * COPYBOOK : CLAT00A1 - TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT00A1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAT-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-FILLER          PIC X(17).
