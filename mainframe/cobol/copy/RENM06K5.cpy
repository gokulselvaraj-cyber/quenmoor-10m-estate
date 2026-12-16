      * ==================================================================
      * COPYBOOK : RENM06K5 - AMER1MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM06K5.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(12).
           05  RENM-SURVEYOR-REF          PIC X(12).
           05  RENM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENM-LINE-COUNT            PIC S9(9) COMP.
           05  RENM-REMARKS               PIC X(120).
           05  RENM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-CURRENCY-CODE         PIC X(3).
           05  RENM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENM-TREATY-REF            PIC X(12).
           05  RENM-FILLER          PIC X(21).
