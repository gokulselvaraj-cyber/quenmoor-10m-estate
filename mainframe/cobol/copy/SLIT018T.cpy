      * ==================================================================
      * COPYBOOK : SLIT018T - APAC TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT018T.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIT-INSURED-NAME          PIC X(60).
           05  SLIT-QUANTITY              PIC S9(9) COMP.
           05  SLIT-REMARKS               PIC X(120).
           05  SLIT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIT-TREATY-REF            PIC X(12).
           05  SLIT-FILLER          PIC X(21).
