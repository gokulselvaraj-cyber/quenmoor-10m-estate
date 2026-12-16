      * ==================================================================
      * COPYBOOK : COVT03XU - BALTIC TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT03XU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(12).
           05  COVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-LIEN-FLAG             PIC X.
           05  COVT-PERIL-CODE            PIC X(4).
           05  COVT-QUANTITY              PIC S9(9) COMP.
           05  COVT-PORT-OF-DISCHARGE     PIC X(5).
           05  COVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-STATUS-CODE           PIC X(3).
           05  COVT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVT-FILLER          PIC X(34).
