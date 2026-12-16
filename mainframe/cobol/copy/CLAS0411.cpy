      * ==================================================================
      * COPYBOOK : CLAS0411 - BALTIC STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS0411.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(16).
           05  CLAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-QUANTITY              PIC S9(9) COMP.
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-FILLER          PIC X(29).
