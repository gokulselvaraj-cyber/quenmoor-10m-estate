      * ==================================================================
      * COPYBOOK : SETH07PR - IBERIA1HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH07PR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(12).
           05  SETH-PORT-OF-DISCHARGE     PIC X(5).
           05  SETH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETH-PERIL-CODE            PIC X(4).
           05  SETH-CANCELLED-FLAG        PIC X.
           05  SETH-TREATY-REF            PIC X(12).
           05  SETH-CONTACT-EMAIL         PIC X(80).
           05  SETH-REMARKS               PIC X(120).
           05  SETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETH-FILLER          PIC X(31).
