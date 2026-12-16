      * ==================================================================
      * COPYBOOK : CLAS075I - NORDIC1STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS075I.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(16).
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-APPROVED-FLAG         PIC X.
           05  CLAS-PRIORITY              PIC S9(9) COMP.
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAS-COUNTRY-CODE          PIC X(2).
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-FILLER          PIC X(22).
