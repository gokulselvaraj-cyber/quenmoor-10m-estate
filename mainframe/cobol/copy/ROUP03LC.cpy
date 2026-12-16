      * ==================================================================
      * COPYBOOK : ROUP03LC - GULF PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP03LC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(12).
           05  ROUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUP-BROKER-REF            PIC X(14).
           05  ROUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUP-PRIORITY              PIC S9(9) COMP.
           05  ROUP-SETTLEMENT-DATE       PIC 9(8).
           05  ROUP-SETTLEMENT-DATE-R REDEFINES ROUP-SETTLEMENT-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-COUNTRY-CODE          PIC X(2).
           05  ROUP-TREATY-REF            PIC X(12).
           05  ROUP-APPROVED-FLAG         PIC X.
           05  ROUP-EFFECTIVE-DATE        PIC 9(8).
           05  ROUP-EFFECTIVE-DATE-R REDEFINES ROUP-EFFECTIVE-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUP-FILLER          PIC X(16).
