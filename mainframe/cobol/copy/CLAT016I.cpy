      * ==================================================================
      * COPYBOOK : CLAT016I - APAC TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT016I.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-CURRENCY-CODE         PIC X(3).
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-VOYAGE-REF            PIC X(16).
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-REMARKS               PIC X(120).
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-CARGO-CLASS           PIC X(4).
           05  CLAT-FILLER          PIC X(34).
