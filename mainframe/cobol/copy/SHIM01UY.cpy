      * ==================================================================
      * COPYBOOK : SHIM01UY - AMER MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM01UY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-UPDATED-TS            PIC X(26).
           05  SHIM-COUNTRY-CODE          PIC X(2).
           05  SHIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-LINE-COUNT            PIC S9(9) COMP.
           05  SHIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-EFFECTIVE-DATE        PIC 9(8).
           05  SHIM-EFFECTIVE-DATE-R REDEFINES SHIM-EFFECTIVE-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-VOYAGE-REF            PIC X(16).
           05  SHIM-FILLER          PIC X(26).
