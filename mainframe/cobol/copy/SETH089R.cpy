      * ==================================================================
      * COPYBOOK : SETH089R - GULF1HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH089R.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-EFFECTIVE-DATE        PIC 9(8).
           05  SETH-EFFECTIVE-DATE-R REDEFINES SETH-EFFECTIVE-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-QUANTITY              PIC S9(9) COMP.
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-VESSEL-NAME           PIC X(40).
           05  SETH-LIEN-FLAG             PIC X.
           05  SETH-REMARKS               PIC X(120).
           05  SETH-COUNTRY-CODE          PIC X(2).
           05  SETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETH-FILLER          PIC X(31).
