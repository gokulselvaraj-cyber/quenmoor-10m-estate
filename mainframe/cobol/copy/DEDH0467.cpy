      * ==================================================================
      * COPYBOOK : DEDH0467 - BALTIC HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH0467.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(16).
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDH-LIEN-FLAG             PIC X.
           05  DEDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDH-CURRENCY-CODE         PIC X(3).
           05  DEDH-SURVEYOR-REF          PIC X(12).
           05  DEDH-INSURED-NAME          PIC X(60).
           05  DEDH-PERIL-CODE            PIC X(4).
           05  DEDH-FILLER          PIC X(23).
