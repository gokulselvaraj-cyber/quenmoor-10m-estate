      * ==================================================================
      * COPYBOOK : RENI03TT - GULF INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI03TT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(10).
           05  RENI-TREATY-REF            PIC X(12).
           05  RENI-PRIORITY              PIC S9(9) COMP.
           05  RENI-CARGO-CLASS           PIC X(4).
           05  RENI-PORT-OF-DISCHARGE     PIC X(5).
           05  RENI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENI-LIEN-FLAG             PIC X.
           05  RENI-SETTLEMENT-DATE       PIC 9(8).
           05  RENI-SETTLEMENT-DATE-R REDEFINES RENI-SETTLEMENT-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-EXPIRY-DATE           PIC 9(8).
           05  RENI-EXPIRY-DATE-R REDEFINES RENI-EXPIRY-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-PERIL-CODE            PIC X(4).
           05  RENI-COUNTRY-CODE          PIC X(2).
           05  RENI-CONTACT-EMAIL         PIC X(80).
           05  RENI-FILLER          PIC X(33).
