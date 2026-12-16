      * ==================================================================
      * COPYBOOK : CERM07XN - GULF1MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM07XN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(12).
           05  CERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERM-VESSEL-NAME           PIC X(40).
           05  CERM-CANCELLED-FLAG        PIC X.
           05  CERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-FILLER          PIC X(27).
