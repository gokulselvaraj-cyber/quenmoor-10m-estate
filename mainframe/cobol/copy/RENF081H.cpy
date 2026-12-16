      * ==================================================================
      * COPYBOOK : RENF081H - GULF1FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF081H.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(10).
           05  RENF-STATUS-CODE           PIC X(3).
           05  RENF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENF-BROKER-REF            PIC X(14).
           05  RENF-CREATED-TS            PIC X(26).
           05  RENF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENF-CANCELLED-FLAG        PIC X.
           05  RENF-PORT-OF-DISCHARGE     PIC X(5).
           05  RENF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENF-FILLER          PIC X(21).
