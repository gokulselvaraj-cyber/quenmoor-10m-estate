      * ==================================================================
      * COPYBOOK : AUDT04FK - BALTIC TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT04FK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(16).
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-PRIORITY              PIC S9(9) COMP.
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-LIEN-FLAG             PIC X.
           05  AUDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDT-QUANTITY              PIC S9(9) COMP.
           05  AUDT-CANCELLED-FLAG        PIC X.
           05  AUDT-CURRENCY-CODE         PIC X(3).
           05  AUDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDT-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDT-VESSEL-NAME           PIC X(40).
           05  AUDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDT-FILLER          PIC X(24).
