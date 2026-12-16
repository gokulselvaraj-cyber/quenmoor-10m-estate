      * ==================================================================
      * COPYBOOK : ROUM06SC - NORDIC1MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM06SC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(16).
           05  ROUM-VESSEL-NAME           PIC X(40).
           05  ROUM-CREATED-TS            PIC X(26).
           05  ROUM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUM-UPDATED-TS            PIC X(26).
           05  ROUM-VOYAGE-REF            PIC X(16).
           05  ROUM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUM-REMARKS               PIC X(120).
           05  ROUM-CONTACT-EMAIL         PIC X(80).
           05  ROUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUM-PORT-OF-LOADING       PIC X(5).
           05  ROUM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUM-FILLER          PIC X(28).
