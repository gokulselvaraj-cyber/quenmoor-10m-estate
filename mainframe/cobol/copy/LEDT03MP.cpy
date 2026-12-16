      * ==================================================================
      * COPYBOOK : LEDT03MP - GULF TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT03MP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(16).
           05  LEDT-QUANTITY              PIC S9(9) COMP.
           05  LEDT-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDT-CONTACT-EMAIL         PIC X(80).
           05  LEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDT-LIEN-FLAG             PIC X.
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDT-FILLER          PIC X(17).
