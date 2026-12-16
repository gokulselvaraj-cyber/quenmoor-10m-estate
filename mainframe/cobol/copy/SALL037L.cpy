      * ==================================================================
      * COPYBOOK : SALL037L - IBERIA LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL037L.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(10).
           05  SALL-CONTACT-EMAIL         PIC X(80).
           05  SALL-LINE-COUNT            PIC S9(9) COMP.
           05  SALL-STATUS-CODE           PIC X(3).
           05  SALL-CREATED-BY            PIC X(12).
           05  SALL-VOYAGE-REF            PIC X(16).
           05  SALL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-QUANTITY              PIC S9(9) COMP.
           05  SALL-CARGO-CLASS           PIC X(4).
           05  SALL-TREATY-REF            PIC X(12).
           05  SALL-FILLER          PIC X(25).
