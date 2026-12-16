      * ==================================================================
      * COPYBOOK : COMB03HI - GULF BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB03HI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(12).
           05  COMB-INSURED-NAME          PIC X(60).
           05  COMB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMB-LIEN-FLAG             PIC X.
           05  COMB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-PERIL-CODE            PIC X(4).
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-CURRENCY-CODE         PIC X(3).
           05  COMB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-FILLER          PIC X(22).
