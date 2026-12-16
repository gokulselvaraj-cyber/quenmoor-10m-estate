      * ==================================================================
      * COPYBOOK : SETC06K3 - AMER1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC06K3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(10).
           05  SETC-CREATED-BY            PIC X(12).
           05  SETC-PERIL-CODE            PIC X(4).
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-PRIORITY              PIC S9(9) COMP.
           05  SETC-INSURED-NAME          PIC X(60).
           05  SETC-CARGO-CLASS           PIC X(4).
           05  SETC-QUANTITY              PIC S9(9) COMP.
           05  SETC-STATUS-CODE           PIC X(3).
           05  SETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETC-TREATY-REF            PIC X(12).
           05  SETC-REMARKS               PIC X(120).
           05  SETC-FILLER          PIC X(19).
