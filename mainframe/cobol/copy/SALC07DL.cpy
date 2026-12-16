      * ==================================================================
      * COPYBOOK : SALC07DL - IBERIA1CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC07DL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(12).
           05  SALC-CREATED-BY            PIC X(12).
           05  SALC-INSURED-NAME          PIC X(60).
           05  SALC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALC-STATUS-CODE           PIC X(3).
           05  SALC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALC-VOYAGE-REF            PIC X(16).
           05  SALC-LINE-COUNT            PIC S9(9) COMP.
           05  SALC-FILLER          PIC X(25).
