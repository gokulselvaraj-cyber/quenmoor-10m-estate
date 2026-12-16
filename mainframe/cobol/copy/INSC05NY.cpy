      * ==================================================================
      * COPYBOOK : INSC05NY - APAC1CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC05NY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-FILLER          PIC X(38).
