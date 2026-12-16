      * ==================================================================
      * COPYBOOK : DEDT0147 - APAC TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT0147.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDT-QUANTITY              PIC S9(9) COMP.
           05  DEDT-CANCELLED-FLAG        PIC X.
           05  DEDT-VESSEL-NAME           PIC X(40).
           05  DEDT-LIEN-FLAG             PIC X.
           05  DEDT-UPDATED-TS            PIC X(26).
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-TREATY-REF            PIC X(12).
           05  DEDT-BROKER-REF            PIC X(14).
           05  DEDT-FILLER          PIC X(23).
