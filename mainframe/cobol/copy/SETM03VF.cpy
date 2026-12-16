      * ==================================================================
      * COPYBOOK : SETM03VF - GULF MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM03VF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(12).
           05  SETM-CURRENCY-CODE         PIC X(3).
           05  SETM-TREATY-REF            PIC X(12).
           05  SETM-REMARKS               PIC X(120).
           05  SETM-UPDATED-TS            PIC X(26).
           05  SETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETM-STATUS-CODE           PIC X(3).
           05  SETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETM-CREATED-BY            PIC X(12).
           05  SETM-FILLER          PIC X(19).
