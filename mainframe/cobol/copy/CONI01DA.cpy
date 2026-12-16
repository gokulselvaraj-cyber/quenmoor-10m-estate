      * ==================================================================
      * COPYBOOK : CONI01DA - APAC INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI01DA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-PERIL-CODE            PIC X(4).
           05  CONI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONI-CANCELLED-FLAG        PIC X.
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(38).
