      * ==================================================================
      * COPYBOOK : BINF033G - IBERIA FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF033G.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(12).
           05  BINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINF-VOYAGE-REF            PIC X(16).
           05  BINF-CURRENCY-CODE         PIC X(3).
           05  BINF-STATUS-CODE           PIC X(3).
           05  BINF-APPROVED-FLAG         PIC X.
           05  BINF-FILLER          PIC X(20).
