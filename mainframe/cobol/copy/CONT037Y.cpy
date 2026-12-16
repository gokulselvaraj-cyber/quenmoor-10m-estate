      * ==================================================================
      * COPYBOOK : CONT037Y - IBERIA TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT037Y.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(16).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-PRIORITY              PIC S9(9) COMP.
           05  CONT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONT-BROKER-REF            PIC X(14).
           05  CONT-VOYAGE-REF            PIC X(16).
           05  CONT-INSURED-NAME          PIC X(60).
           05  CONT-PORT-OF-LOADING       PIC X(5).
           05  CONT-FILLER          PIC X(38).
