      * ==================================================================
      * COPYBOOK : CLAS0551 - EMEA1STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS0551.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(16).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-APPROVED-FLAG         PIC X.
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-UPDATED-TS            PIC X(26).
           05  CLAS-QUANTITY              PIC S9(9) COMP.
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-FILLER          PIC X(29).
