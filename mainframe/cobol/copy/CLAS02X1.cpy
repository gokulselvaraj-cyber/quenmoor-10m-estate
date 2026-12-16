      * ==================================================================
      * COPYBOOK : CLAS02X1 - IBERIA STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS02X1.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-EXPIRY-DATE           PIC 9(8).
           05  CLAS-EXPIRY-DATE-R REDEFINES CLAS-EXPIRY-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-PERIL-CODE            PIC X(4).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-PRIORITY              PIC S9(9) COMP.
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-CREATED-BY            PIC X(12).
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-FILLER          PIC X(29).
