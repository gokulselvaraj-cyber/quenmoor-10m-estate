      * ==================================================================
      * COPYBOOK : PERT078V - IBERIA1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT078V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-LINE-COUNT            PIC S9(9) COMP.
           05  PERT-CURRENCY-CODE         PIC X(3).
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-CREATED-BY            PIC X(12).
           05  PERT-COUNTRY-CODE          PIC X(2).
           05  PERT-PORT-OF-DISCHARGE     PIC X(5).
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-SURVEYOR-REF          PIC X(12).
           05  PERT-STATUS-CODE           PIC X(3).
           05  PERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-FILLER          PIC X(23).
