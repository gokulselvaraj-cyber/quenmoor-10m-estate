      * ==================================================================
      * COPYBOOK : COVI0236 - AMER INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI0236.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(10).
           05  COVI-PERIL-CODE            PIC X(4).
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-LINE-COUNT            PIC S9(9) COMP.
           05  COVI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-PORT-OF-LOADING       PIC X(5).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-COUNTRY-CODE          PIC X(2).
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVI-CURRENCY-CODE         PIC X(3).
           05  COVI-FILLER          PIC X(34).
