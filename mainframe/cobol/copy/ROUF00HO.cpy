      * ==================================================================
      * COPYBOOK : ROUF00HO - FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF00HO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(12).
           05  ROUF-QUANTITY              PIC S9(9) COMP.
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-BROKER-REF            PIC X(14).
           05  ROUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUF-CONTACT-EMAIL         PIC X(80).
           05  ROUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-FILLER          PIC X(28).
