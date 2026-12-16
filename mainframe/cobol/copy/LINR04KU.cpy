      * ==================================================================
      * COPYBOOK : LINR04KU - LEVANT REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR04KU.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(12).
           05  LINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINR-PERIL-CODE            PIC X(4).
           05  LINR-LIEN-FLAG             PIC X.
           05  LINR-BROKER-REF            PIC X(14).
           05  LINR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINR-PORT-OF-LOADING       PIC X(5).
           05  LINR-REMARKS               PIC X(120).
           05  LINR-FILLER          PIC X(22).
