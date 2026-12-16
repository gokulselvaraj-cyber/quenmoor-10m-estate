      * ==================================================================
      * COPYBOOK : CERF07QZ - IBERIA1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF07QZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-PORT-OF-LOADING       PIC X(5).
           05  CERF-LINE-COUNT            PIC S9(9) COMP.
           05  CERF-CARGO-CLASS           PIC X(4).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-PRIORITY              PIC S9(9) COMP.
           05  CERF-FILLER          PIC X(27).
