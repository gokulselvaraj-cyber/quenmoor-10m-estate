      * ==================================================================
      * COPYBOOK : CLAS01LI - APAC STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS01LI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-VOYAGE-REF            PIC X(16).
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-FILLER          PIC X(22).
