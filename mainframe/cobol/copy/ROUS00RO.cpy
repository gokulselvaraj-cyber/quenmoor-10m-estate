      * ==================================================================
      * COPYBOOK : ROUS00RO - EMEA STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS00RO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(10).
           05  ROUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUS-PORT-OF-LOADING       PIC X(5).
           05  ROUS-TREATY-REF            PIC X(12).
           05  ROUS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUS-LIEN-FLAG             PIC X.
           05  ROUS-BROKER-REF            PIC X(14).
           05  ROUS-QUANTITY              PIC S9(9) COMP.
           05  ROUS-FILLER          PIC X(28).
