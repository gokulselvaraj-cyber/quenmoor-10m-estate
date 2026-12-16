      * ==================================================================
      * COPYBOOK : SETH039R - IBERIA HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH039R.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(12).
           05  SETH-SURVEYOR-REF          PIC X(12).
           05  SETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETH-PORT-OF-LOADING       PIC X(5).
           05  SETH-COUNTRY-CODE          PIC X(2).
           05  SETH-CURRENCY-CODE         PIC X(3).
           05  SETH-EXPIRY-DATE           PIC 9(8).
           05  SETH-EXPIRY-DATE-R REDEFINES SETH-EXPIRY-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-VESSEL-NAME           PIC X(40).
           05  SETH-PERIL-CODE            PIC X(4).
           05  SETH-FILLER          PIC X(31).
