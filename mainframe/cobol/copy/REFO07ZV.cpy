      * ==================================================================
      * COPYBOOK : REFO07ZV - GULF1OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO07ZV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(12).
           05  REFO-CANCELLED-FLAG        PIC X.
           05  REFO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFO-LIEN-FLAG             PIC X.
           05  REFO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFO-INSURED-NAME          PIC X(60).
           05  REFO-VOYAGE-REF            PIC X(16).
           05  REFO-UPDATED-TS            PIC X(26).
           05  REFO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFO-VESSEL-NAME           PIC X(40).
           05  REFO-FILLER          PIC X(35).
