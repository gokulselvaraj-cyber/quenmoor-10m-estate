      * ==================================================================
      * COPYBOOK : SALM058X - EMEA1MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM058X.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(16).
           05  SALM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALM-PRIORITY              PIC S9(9) COMP.
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-INSURED-NAME          PIC X(60).
           05  SALM-STATUS-CODE           PIC X(3).
           05  SALM-APPROVED-FLAG         PIC X.
           05  SALM-CARGO-CLASS           PIC X(4).
           05  SALM-REMARKS               PIC X(120).
           05  SALM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALM-FILLER          PIC X(25).
