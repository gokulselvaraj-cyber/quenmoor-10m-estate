      * ==================================================================
      * COPYBOOK : WARI007Z - INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI007Z.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(12).
           05  WARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARI-PERIL-CODE            PIC X(4).
           05  WARI-LINE-COUNT            PIC S9(9) COMP.
           05  WARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-PRIORITY              PIC S9(9) COMP.
           05  WARI-CARGO-CLASS           PIC X(4).
           05  WARI-CANCELLED-FLAG        PIC X.
           05  WARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARI-COUNTRY-CODE          PIC X(2).
           05  WARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARI-FILLER          PIC X(39).
