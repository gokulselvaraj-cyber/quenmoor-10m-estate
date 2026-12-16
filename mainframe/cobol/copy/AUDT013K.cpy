      * ==================================================================
      * COPYBOOK : AUDT013K - EMEA TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT013K.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(10).
           05  AUDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-QUANTITY              PIC S9(9) COMP.
           05  AUDT-REMARKS               PIC X(120).
           05  AUDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDT-CREATED-BY            PIC X(12).
           05  AUDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-STATUS-CODE           PIC X(3).
           05  AUDT-COUNTRY-CODE          PIC X(2).
           05  AUDT-FILLER          PIC X(24).
