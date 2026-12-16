      * ==================================================================
      * COPYBOOK : CLAT02AI - NORDIC TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT02AI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-CURRENCY-CODE         PIC X(3).
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-TREATY-REF            PIC X(12).
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-FILLER          PIC X(34).
