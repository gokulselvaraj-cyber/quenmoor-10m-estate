      * ==================================================================
      * COPYBOOK : CURT00RF - EMEA TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT00RF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(12).
           05  CURT-REMARKS               PIC X(120).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURT-QUANTITY              PIC S9(9) COMP.
           05  CURT-LINE-COUNT            PIC S9(9) COMP.
           05  CURT-CONTACT-EMAIL         PIC X(80).
           05  CURT-BROKER-REF            PIC X(14).
           05  CURT-PORT-OF-DISCHARGE     PIC X(5).
           05  CURT-CREATED-TS            PIC X(26).
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-FILLER          PIC X(19).
