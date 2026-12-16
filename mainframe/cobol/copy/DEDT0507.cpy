      * ==================================================================
      * COPYBOOK : DEDT0507 - EMEA1TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT0507.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-UPDATED-TS            PIC X(26).
           05  DEDT-SURVEYOR-REF          PIC X(12).
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-PORT-OF-LOADING       PIC X(5).
           05  DEDT-BROKER-REF            PIC X(14).
           05  DEDT-CREATED-BY            PIC X(12).
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-PERIL-CODE            PIC X(4).
           05  DEDT-FILLER          PIC X(23).
