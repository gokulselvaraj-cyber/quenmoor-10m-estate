      * ==================================================================
      * COPYBOOK : CURT043F - BALTIC TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT043F.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(10).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-PORT-OF-DISCHARGE     PIC X(5).
           05  CURT-LIEN-FLAG             PIC X.
           05  CURT-SURVEYOR-REF          PIC X(12).
           05  CURT-VOYAGE-REF            PIC X(16).
           05  CURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURT-FILLER          PIC X(19).
