      * ==================================================================
      * COPYBOOK : RENI00HT - INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI00HT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(16).
           05  RENI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENI-REMARKS               PIC X(120).
           05  RENI-PERIL-CODE            PIC X(4).
           05  RENI-BROKER-REF            PIC X(14).
           05  RENI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-CREATED-BY            PIC X(12).
           05  RENI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENI-CREATED-TS            PIC X(26).
           05  RENI-LIEN-FLAG             PIC X.
           05  RENI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-INSURED-NAME          PIC X(60).
           05  RENI-FILLER          PIC X(33).
