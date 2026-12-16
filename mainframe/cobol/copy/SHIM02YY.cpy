      * ==================================================================
      * COPYBOOK : SHIM02YY - IBERIA MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM02YY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-COUNTRY-CODE          PIC X(2).
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-PORT-OF-LOADING       PIC X(5).
           05  SHIM-BROKER-REF            PIC X(14).
           05  SHIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIM-QUANTITY              PIC S9(9) COMP.
           05  SHIM-EFFECTIVE-DATE        PIC 9(8).
           05  SHIM-EFFECTIVE-DATE-R REDEFINES SHIM-EFFECTIVE-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIM-FILLER          PIC X(26).
