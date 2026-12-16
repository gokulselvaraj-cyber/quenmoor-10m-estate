      * ==================================================================
      * COPYBOOK : CESL03BV - IBERIA LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL03BV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(10).
           05  CESL-VOYAGE-REF            PIC X(16).
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-QUANTITY              PIC S9(9) COMP.
           05  CESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-CREATED-TS            PIC X(26).
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-CONTACT-EMAIL         PIC X(80).
           05  CESL-FILLER          PIC X(35).
