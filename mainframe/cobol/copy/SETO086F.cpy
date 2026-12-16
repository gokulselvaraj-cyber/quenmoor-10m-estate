      * ==================================================================
      * COPYBOOK : SETO086F - GULF1OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO086F.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(10).
           05  SETO-CREATED-TS            PIC X(26).
           05  SETO-CONTACT-EMAIL         PIC X(80).
           05  SETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-TREATY-REF            PIC X(12).
           05  SETO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-FILLER          PIC X(31).
