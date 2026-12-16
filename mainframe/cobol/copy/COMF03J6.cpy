      * ==================================================================
      * COPYBOOK : COMF03J6 - GULF FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF03J6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(16).
           05  COMF-STATUS-CODE           PIC X(3).
           05  COMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMF-VESSEL-NAME           PIC X(40).
           05  COMF-CURRENCY-CODE         PIC X(3).
           05  COMF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMF-SURVEYOR-REF          PIC X(12).
           05  COMF-VOYAGE-REF            PIC X(16).
           05  COMF-CARGO-CLASS           PIC X(4).
           05  COMF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMF-FILLER          PIC X(34).
