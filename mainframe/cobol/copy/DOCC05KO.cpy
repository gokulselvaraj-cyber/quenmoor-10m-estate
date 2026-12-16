      * ==================================================================
      * COPYBOOK : DOCC05KO - APAC1CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC05KO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(10).
           05  DOCC-CURRENCY-CODE         PIC X(3).
           05  DOCC-UPDATED-TS            PIC X(26).
           05  DOCC-APPROVED-FLAG         PIC X.
           05  DOCC-BROKER-REF            PIC X(14).
           05  DOCC-VOYAGE-REF            PIC X(16).
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-CARGO-CLASS           PIC X(4).
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-FILLER          PIC X(16).
