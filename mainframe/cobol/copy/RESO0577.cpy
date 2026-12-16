      * ==================================================================
      * COPYBOOK : RESO0577 - EMEA1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO0577.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(12).
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-CURRENCY-CODE         PIC X(3).
           05  RESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-STATUS-CODE           PIC X(3).
           05  RESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESO-PORT-OF-LOADING       PIC X(5).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESO-VESSEL-NAME           PIC X(40).
           05  RESO-FILLER          PIC X(35).
