      * ==================================================================
      * COPYBOOK : CLAS04XI - LEVANT STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS04XI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-QUANTITY              PIC S9(9) COMP.
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-COUNTRY-CODE          PIC X(2).
           05  CLAS-CANCELLED-FLAG        PIC X.
           05  CLAS-PRIORITY              PIC S9(9) COMP.
           05  CLAS-FILLER          PIC X(22).
