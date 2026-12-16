      * ==================================================================
      * COPYBOOK : RETC03K8 - GULF CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC03K8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-STATUS-CODE           PIC X(3).
           05  RETC-REMARKS               PIC X(120).
           05  RETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETC-PORT-OF-LOADING       PIC X(5).
           05  RETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETC-PERIL-CODE            PIC X(4).
           05  RETC-FILLER          PIC X(24).
