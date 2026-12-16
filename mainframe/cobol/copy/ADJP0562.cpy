      * ==================================================================
      * COPYBOOK : ADJP0562 - EMEA1PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP0562.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJP-VESSEL-NAME           PIC X(40).
           05  ADJP-QUANTITY              PIC S9(9) COMP.
           05  ADJP-STATUS-CODE           PIC X(3).
           05  ADJP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJP-REMARKS               PIC X(120).
           05  ADJP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJP-CURRENCY-CODE         PIC X(3).
           05  ADJP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJP-FILLER          PIC X(18).
