      * ==================================================================
      * COPYBOOK : DEDT02S7 - IBERIA TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT02S7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(16).
           05  DEDT-PERIL-CODE            PIC X(4).
           05  DEDT-COUNTRY-CODE          PIC X(2).
           05  DEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDT-UPDATED-TS            PIC X(26).
           05  DEDT-PRIORITY              PIC S9(9) COMP.
           05  DEDT-TREATY-REF            PIC X(12).
           05  DEDT-CREATED-TS            PIC X(26).
           05  DEDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDT-FILLER          PIC X(23).
