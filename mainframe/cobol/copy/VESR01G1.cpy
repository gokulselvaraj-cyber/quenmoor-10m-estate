      * ==================================================================
      * COPYBOOK : VESR01G1 - APAC REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR01G1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-QUANTITY              PIC S9(9) COMP.
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESR-VESSEL-NAME           PIC X(40).
           05  VESR-PORT-OF-LOADING       PIC X(5).
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-LINE-COUNT            PIC S9(9) COMP.
           05  VESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESR-FILLER          PIC X(17).
