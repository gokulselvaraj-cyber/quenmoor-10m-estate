      * ==================================================================
      * COPYBOOK : AUDT027K - AMER TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT027K.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(12).
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-REMARKS               PIC X(120).
           05  AUDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDT-PERIL-CODE            PIC X(4).
           05  AUDT-PRIORITY              PIC S9(9) COMP.
           05  AUDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-CONTACT-EMAIL         PIC X(80).
           05  AUDT-FILLER          PIC X(24).
