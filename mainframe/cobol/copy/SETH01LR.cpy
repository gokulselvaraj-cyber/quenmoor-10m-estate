      * ==================================================================
      * COPYBOOK : SETH01LR - APAC HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH01LR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-TREATY-REF            PIC X(12).
           05  SETH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETH-SURVEYOR-REF          PIC X(12).
           05  SETH-COUNTRY-CODE          PIC X(2).
           05  SETH-SETTLEMENT-DATE       PIC 9(8).
           05  SETH-SETTLEMENT-DATE-R REDEFINES SETH-SETTLEMENT-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETH-EXPIRY-DATE           PIC 9(8).
           05  SETH-EXPIRY-DATE-R REDEFINES SETH-EXPIRY-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-PORT-OF-DISCHARGE     PIC X(5).
           05  SETH-STATUS-CODE           PIC X(3).
           05  SETH-PRIORITY              PIC S9(9) COMP.
           05  SETH-REMARKS               PIC X(120).
           05  SETH-CURRENCY-CODE         PIC X(3).
           05  SETH-FILLER          PIC X(31).
