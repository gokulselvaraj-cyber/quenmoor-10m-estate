      * ==================================================================
      * COPYBOOK : RESP04D7 - BALTIC PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP04D7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(10).
           05  RESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESP-PERIL-CODE            PIC X(4).
           05  RESP-APPROVED-FLAG         PIC X.
           05  RESP-COUNTRY-CODE          PIC X(2).
           05  RESP-CANCELLED-FLAG        PIC X.
           05  RESP-SURVEYOR-REF          PIC X(12).
           05  RESP-INSURED-NAME          PIC X(60).
           05  RESP-CREATED-BY            PIC X(12).
           05  RESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESP-FILLER          PIC X(35).
