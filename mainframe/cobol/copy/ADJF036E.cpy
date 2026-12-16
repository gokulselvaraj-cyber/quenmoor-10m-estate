      * ==================================================================
      * COPYBOOK : ADJF036E - IBERIA FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF036E.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-VESSEL-NAME           PIC X(40).
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-CREATED-TS            PIC X(26).
           05  ADJF-QUANTITY              PIC S9(9) COMP.
           05  ADJF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJF-PRIORITY              PIC S9(9) COMP.
           05  ADJF-CURRENCY-CODE         PIC X(3).
           05  ADJF-VOYAGE-REF            PIC X(16).
           05  ADJF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJF-BROKER-REF            PIC X(14).
           05  ADJF-FILLER          PIC X(30).
