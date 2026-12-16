      * ==================================================================
      * COPYBOOK : CONI03IC - GULF INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI03IC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONI-UPDATED-TS            PIC X(26).
           05  CONI-PORT-OF-LOADING       PIC X(5).
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-FILLER          PIC X(28).
