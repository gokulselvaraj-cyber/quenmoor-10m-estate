      * ==================================================================
      * COPYBOOK : CLAT05MI - APAC1TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT05MI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-FILLER          PIC X(34).
