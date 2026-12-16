      * ==================================================================
      * COPYBOOK : CURI03CR - GULF INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI03CR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(16).
           05  CURI-STATUS-CODE           PIC X(3).
           05  CURI-QUANTITY              PIC S9(9) COMP.
           05  CURI-INSURED-NAME          PIC X(60).
           05  CURI-VESSEL-NAME           PIC X(40).
           05  CURI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURI-APPROVED-FLAG         PIC X.
           05  CURI-CREATED-BY            PIC X(12).
           05  CURI-FILLER          PIC X(19).
