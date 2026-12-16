      * ==================================================================
      * COPYBOOK : SETH00HR - HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH00HR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(12).
           05  SETH-VESSEL-NAME           PIC X(40).
           05  SETH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETH-EFFECTIVE-DATE        PIC 9(8).
           05  SETH-EFFECTIVE-DATE-R REDEFINES SETH-EFFECTIVE-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-CREATED-TS            PIC X(26).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-TREATY-REF            PIC X(12).
           05  SETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETH-QUANTITY              PIC S9(9) COMP.
           05  SETH-UPDATED-TS            PIC X(26).
           05  SETH-CARGO-CLASS           PIC X(4).
           05  SETH-LIEN-FLAG             PIC X.
           05  SETH-FILLER          PIC X(31).
