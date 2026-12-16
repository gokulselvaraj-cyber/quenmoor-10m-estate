      * ==================================================================
      * COPYBOOK : PRET02VT - IBERIA TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET02VT.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(10).
           05  PRET-SURVEYOR-REF          PIC X(12).
           05  PRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRET-INSURED-NAME          PIC X(60).
           05  PRET-PORT-OF-LOADING       PIC X(5).
           05  PRET-QUANTITY              PIC S9(9) COMP.
           05  PRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PRET-TREATY-REF            PIC X(12).
           05  PRET-APPROVED-FLAG         PIC X.
           05  PRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRET-VOYAGE-REF            PIC X(16).
           05  PRET-CURRENCY-CODE         PIC X(3).
           05  PRET-FILLER          PIC X(33).
