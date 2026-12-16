      * ==================================================================
      * COPYBOOK : CLAF0371 - IBERIA FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF0371.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-TREATY-REF            PIC X(12).
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-CONTACT-EMAIL         PIC X(80).
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAF-SURVEYOR-REF          PIC X(12).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-VOYAGE-REF            PIC X(16).
           05  CLAF-FILLER          PIC X(29).
