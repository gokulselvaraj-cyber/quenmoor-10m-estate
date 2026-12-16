      * ==================================================================
      * COPYBOOK : CERF012Z - EMEA FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF012Z.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-INSURED-NAME          PIC X(60).
           05  CERF-STATUS-CODE           PIC X(3).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERF-PORT-OF-DISCHARGE     PIC X(5).
           05  CERF-APPROVED-FLAG         PIC X.
           05  CERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-FILLER          PIC X(27).
