      * ==================================================================
      * COPYBOOK : AUDT08BK - GULF1TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT08BK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(12).
           05  AUDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDT-LIEN-FLAG             PIC X.
           05  AUDT-PRIORITY              PIC S9(9) COMP.
           05  AUDT-TREATY-REF            PIC X(12).
           05  AUDT-VOYAGE-REF            PIC X(16).
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDT-PERIL-CODE            PIC X(4).
           05  AUDT-FILLER          PIC X(24).
