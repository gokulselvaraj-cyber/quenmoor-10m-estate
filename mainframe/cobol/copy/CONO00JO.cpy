      * ==================================================================
      * COPYBOOK : CONO00JO - OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO00JO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-CREATED-BY            PIC X(12).
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-PRIORITY              PIC S9(9) COMP.
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-FILLER          PIC X(28).
