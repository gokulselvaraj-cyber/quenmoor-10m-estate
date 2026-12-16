      * ==================================================================
      * COPYBOOK : WARS045N - BALTIC STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS045N.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-CURRENCY-CODE         PIC X(3).
           05  WARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-CONTACT-EMAIL         PIC X(80).
           05  WARS-CARGO-CLASS           PIC X(4).
           05  WARS-INSURED-NAME          PIC X(60).
           05  WARS-PERIL-CODE            PIC X(4).
           05  WARS-CANCELLED-FLAG        PIC X.
           05  WARS-QUANTITY              PIC S9(9) COMP.
           05  WARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARS-VOYAGE-REF            PIC X(16).
           05  WARS-FILLER          PIC X(27).
