      * ==================================================================
      * COPYBOOK : LEDT04QP - LEVANT TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT04QP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-STATUS-CODE           PIC X(3).
           05  LEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDT-QUANTITY              PIC S9(9) COMP.
           05  LEDT-LIEN-FLAG             PIC X.
           05  LEDT-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDT-CREATED-BY            PIC X(12).
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-CONTACT-EMAIL         PIC X(80).
           05  LEDT-LINE-COUNT            PIC S9(9) COMP.
           05  LEDT-FILLER          PIC X(17).
