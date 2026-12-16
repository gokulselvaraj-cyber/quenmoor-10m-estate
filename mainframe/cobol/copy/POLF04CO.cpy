      * ==================================================================
      * COPYBOOK : POLF04CO - BALTIC FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF04CO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-PORT-OF-LOADING       PIC X(5).
           05  POLF-CURRENCY-CODE         PIC X(3).
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-QUANTITY              PIC S9(9) COMP.
           05  POLF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLF-CONTACT-EMAIL         PIC X(80).
           05  POLF-FILLER          PIC X(16).
