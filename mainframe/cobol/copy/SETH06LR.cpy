      * ==================================================================
      * COPYBOOK : SETH06LR - AMER1HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH06LR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-BROKER-REF            PIC X(14).
           05  SETH-TREATY-REF            PIC X(12).
           05  SETH-CONTACT-EMAIL         PIC X(80).
           05  SETH-LINE-COUNT            PIC S9(9) COMP.
           05  SETH-PORT-OF-LOADING       PIC X(5).
           05  SETH-VESSEL-NAME           PIC X(40).
           05  SETH-UPDATED-TS            PIC X(26).
           05  SETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-FILLER          PIC X(31).
