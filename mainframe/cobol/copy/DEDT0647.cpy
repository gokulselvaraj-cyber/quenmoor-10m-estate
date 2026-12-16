      * ==================================================================
      * COPYBOOK : DEDT0647 - AMER1TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT0647.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(16).
           05  DEDT-PORT-OF-LOADING       PIC X(5).
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-REMARKS               PIC X(120).
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDT-UPDATED-TS            PIC X(26).
           05  DEDT-COUNTRY-CODE          PIC X(2).
           05  DEDT-CREATED-TS            PIC X(26).
           05  DEDT-FILLER          PIC X(23).
