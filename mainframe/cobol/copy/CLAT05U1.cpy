      * ==================================================================
      * COPYBOOK : CLAT05U1 - APAC1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT05U1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(16).
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-VOYAGE-REF            PIC X(16).
           05  CLAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-FILLER          PIC X(17).
