      * ==================================================================
      * COPYBOOK : RECM05AK - EMEA1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM05AK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(16).
           05  RECM-QUANTITY              PIC S9(9) COMP.
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-PRIORITY              PIC S9(9) COMP.
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-BROKER-REF            PIC X(14).
           05  RECM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-FILLER          PIC X(36).
