      * ==================================================================
      * COPYBOOK : SURT07DG - IBERIA1TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT07DG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(12).
           05  SURT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURT-PRIORITY              PIC S9(9) COMP.
           05  SURT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURT-QUANTITY              PIC S9(9) COMP.
           05  SURT-VOYAGE-REF            PIC X(16).
           05  SURT-PERIL-CODE            PIC X(4).
           05  SURT-FILLER          PIC X(20).
