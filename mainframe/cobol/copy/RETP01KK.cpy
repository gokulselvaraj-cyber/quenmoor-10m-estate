      * ==================================================================
      * COPYBOOK : RETP01KK - APAC PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP01KK.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(10).
           05  RETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETP-APPROVED-FLAG         PIC X.
           05  RETP-CREATED-BY            PIC X(12).
           05  RETP-CURRENCY-CODE         PIC X(3).
           05  RETP-PERIL-CODE            PIC X(4).
           05  RETP-VOYAGE-REF            PIC X(16).
           05  RETP-SURVEYOR-REF          PIC X(12).
           05  RETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETP-FILLER          PIC X(36).
