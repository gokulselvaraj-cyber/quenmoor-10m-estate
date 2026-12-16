      * ==================================================================
      * COPYBOOK : RESM0347 - IBERIA MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM0347.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(12).
           05  RESM-REMARKS               PIC X(120).
           05  RESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESM-INSURED-NAME          PIC X(60).
           05  RESM-BROKER-REF            PIC X(14).
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-QUANTITY              PIC S9(9) COMP.
           05  RESM-TREATY-REF            PIC X(12).
           05  RESM-FILLER          PIC X(23).
