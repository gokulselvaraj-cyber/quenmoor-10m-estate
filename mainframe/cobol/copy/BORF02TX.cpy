      * ==================================================================
      * COPYBOOK : BORF02TX - IBERIA FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF02TX.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(12).
           05  BORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-QUANTITY              PIC S9(9) COMP.
           05  BORF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORF-SURVEYOR-REF          PIC X(12).
           05  BORF-STATUS-CODE           PIC X(3).
           05  BORF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-TREATY-REF            PIC X(12).
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORF-FILLER          PIC X(37).
