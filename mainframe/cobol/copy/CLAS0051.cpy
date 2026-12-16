      * ==================================================================
      * COPYBOOK : CLAS0051 - STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS0051.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-SETTLEMENT-DATE       PIC 9(8).
           05  CLAS-SETTLEMENT-DATE-R REDEFINES CLAS-SETTLEMENT-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-SURVEYOR-REF          PIC X(12).
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-PORT-OF-LOADING       PIC X(5).
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-FILLER          PIC X(29).
