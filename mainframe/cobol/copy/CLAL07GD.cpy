      * ==================================================================
      * COPYBOOK : CLAL07GD - IBERIA1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL07GD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(10).
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-FILLER          PIC X(29).
