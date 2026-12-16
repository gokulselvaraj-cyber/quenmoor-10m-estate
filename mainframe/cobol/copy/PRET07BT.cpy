      * ==================================================================
      * COPYBOOK : PRET07BT - IBERIA1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET07BT.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(12).
           05  PRET-INSURED-NAME          PIC X(60).
           05  PRET-CREATED-TS            PIC X(26).
           05  PRET-LINE-COUNT            PIC S9(9) COMP.
           05  PRET-PRIORITY              PIC S9(9) COMP.
           05  PRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRET-PORT-OF-LOADING       PIC X(5).
           05  PRET-BROKER-REF            PIC X(14).
           05  PRET-FILLER          PIC X(33).
