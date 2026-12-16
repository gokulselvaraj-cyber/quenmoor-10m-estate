      * ==================================================================
      * COPYBOOK : CLAS02D1 - NORDIC STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS02D1.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-PORT-OF-LOADING       PIC X(5).
           05  CLAS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-APPROVED-FLAG         PIC X.
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-UPDATED-TS            PIC X(26).
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-FILLER          PIC X(29).
