      * ==================================================================
      * COPYBOOK : CLAS03H1 - GULF STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS03H1.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-PERIL-CODE            PIC X(4).
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-FILLER          PIC X(29).
