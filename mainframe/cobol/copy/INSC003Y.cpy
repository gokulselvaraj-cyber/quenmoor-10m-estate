      * ==================================================================
      * COPYBOOK : INSC003Y - CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC003Y.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-FILLER          PIC X(38).
