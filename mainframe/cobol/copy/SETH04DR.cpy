      * ==================================================================
      * COPYBOOK : SETH04DR - BALTIC HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH04DR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(16).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETH-TREATY-REF            PIC X(12).
           05  SETH-APPROVED-FLAG         PIC X.
           05  SETH-QUANTITY              PIC S9(9) COMP.
           05  SETH-EFFECTIVE-DATE        PIC 9(8).
           05  SETH-EFFECTIVE-DATE-R REDEFINES SETH-EFFECTIVE-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-LINE-COUNT            PIC S9(9) COMP.
           05  SETH-FILLER          PIC X(31).
