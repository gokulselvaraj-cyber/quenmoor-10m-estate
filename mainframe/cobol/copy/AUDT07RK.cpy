      * ==================================================================
      * COPYBOOK : AUDT07RK - IBERIA1TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT07RK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(12).
           05  AUDT-CARGO-CLASS           PIC X(4).
           05  AUDT-UPDATED-TS            PIC X(26).
           05  AUDT-TREATY-REF            PIC X(12).
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDT-VOYAGE-REF            PIC X(16).
           05  AUDT-CREATED-TS            PIC X(26).
           05  AUDT-PERIL-CODE            PIC X(4).
           05  AUDT-CURRENCY-CODE         PIC X(3).
           05  AUDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDT-CREATED-BY            PIC X(12).
           05  AUDT-FILLER          PIC X(24).
