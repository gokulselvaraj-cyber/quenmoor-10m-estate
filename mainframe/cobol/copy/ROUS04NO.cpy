      * ==================================================================
      * COPYBOOK : ROUS04NO - LEVANT STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS04NO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(12).
           05  ROUS-LIEN-FLAG             PIC X.
           05  ROUS-APPROVED-FLAG         PIC X.
           05  ROUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUS-REMARKS               PIC X(120).
           05  ROUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUS-INSURED-NAME          PIC X(60).
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUS-QUANTITY              PIC S9(9) COMP.
           05  ROUS-FILLER          PIC X(28).
