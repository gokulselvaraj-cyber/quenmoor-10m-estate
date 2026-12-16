      * ==================================================================
      * COPYBOOK : CLAS025I - AMER STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS025I.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-PORT-OF-LOADING       PIC X(5).
           05  CLAS-VOYAGE-REF            PIC X(16).
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-APPROVED-FLAG         PIC X.
           05  CLAS-FILLER          PIC X(22).
