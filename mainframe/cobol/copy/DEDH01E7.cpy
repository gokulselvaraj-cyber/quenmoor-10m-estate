      * ==================================================================
      * COPYBOOK : DEDH01E7 - APAC HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH01E7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(16).
           05  DEDH-LIEN-FLAG             PIC X.
           05  DEDH-CURRENCY-CODE         PIC X(3).
           05  DEDH-STATUS-CODE           PIC X(3).
           05  DEDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-PERIL-CODE            PIC X(4).
           05  DEDH-BROKER-REF            PIC X(14).
           05  DEDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDH-FILLER          PIC X(23).
