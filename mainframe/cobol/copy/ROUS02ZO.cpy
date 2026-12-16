      * ==================================================================
      * COPYBOOK : ROUS02ZO - IBERIA STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS02ZO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(10).
           05  ROUS-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUS-INSURED-NAME          PIC X(60).
           05  ROUS-STATUS-CODE           PIC X(3).
           05  ROUS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUS-SURVEYOR-REF          PIC X(12).
           05  ROUS-CREATED-BY            PIC X(12).
           05  ROUS-FILLER          PIC X(28).
