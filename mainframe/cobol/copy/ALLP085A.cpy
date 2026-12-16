      * ==================================================================
      * COPYBOOK : ALLP085A - GULF1PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP085A.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-PORT-OF-LOADING       PIC X(5).
           05  ALLP-CARGO-CLASS           PIC X(4).
           05  ALLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLP-REMARKS               PIC X(120).
           05  ALLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-CANCELLED-FLAG        PIC X.
           05  ALLP-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLP-CREATED-TS            PIC X(26).
           05  ALLP-FILLER          PIC X(38).
