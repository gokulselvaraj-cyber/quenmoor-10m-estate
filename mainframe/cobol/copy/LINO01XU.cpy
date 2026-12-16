      * ==================================================================
      * COPYBOOK : LINO01XU - AMER OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO01XU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(10).
           05  LINO-PORT-OF-DISCHARGE     PIC X(5).
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINO-CARGO-CLASS           PIC X(4).
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-TREATY-REF            PIC X(12).
           05  LINO-FILLER          PIC X(34).
