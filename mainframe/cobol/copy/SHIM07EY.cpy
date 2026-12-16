      * ==================================================================
      * COPYBOOK : SHIM07EY - IBERIA1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM07EY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(10).
           05  SHIM-CONTACT-EMAIL         PIC X(80).
           05  SHIM-TREATY-REF            PIC X(12).
           05  SHIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIM-APPROVED-FLAG         PIC X.
           05  SHIM-CURRENCY-CODE         PIC X(3).
           05  SHIM-SURVEYOR-REF          PIC X(12).
           05  SHIM-EFFECTIVE-DATE        PIC 9(8).
           05  SHIM-EFFECTIVE-DATE-R REDEFINES SHIM-EFFECTIVE-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-FILLER          PIC X(26).
