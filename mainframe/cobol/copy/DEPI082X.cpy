      * ==================================================================
      * COPYBOOK : DEPI082X - GULF1INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI082X.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(10).
           05  DEPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPI-PORT-OF-LOADING       PIC X(5).
           05  DEPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPI-PERIL-CODE            PIC X(4).
           05  DEPI-COUNTRY-CODE          PIC X(2).
           05  DEPI-FILLER          PIC X(25).
