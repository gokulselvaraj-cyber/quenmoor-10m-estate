      * ==================================================================
      * COPYBOOK : SETH075R - NORDIC1HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH075R.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-STATUS-CODE           PIC X(3).
           05  SETH-CANCELLED-FLAG        PIC X.
           05  SETH-BROKER-REF            PIC X(14).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-LIEN-FLAG             PIC X.
           05  SETH-VOYAGE-REF            PIC X(16).
           05  SETH-COUNTRY-CODE          PIC X(2).
           05  SETH-CONTACT-EMAIL         PIC X(80).
           05  SETH-INSURED-NAME          PIC X(60).
           05  SETH-EXPIRY-DATE           PIC 9(8).
           05  SETH-EXPIRY-DATE-R REDEFINES SETH-EXPIRY-DATE.
               10  SETH-YYYY  PIC 9(4).
               10  SETH-MM    PIC 99.
               10  SETH-DD    PIC 99.
           05  SETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETH-CURRENCY-CODE         PIC X(3).
           05  SETH-FILLER          PIC X(31).
