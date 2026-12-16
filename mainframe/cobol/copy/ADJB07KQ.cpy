      * ==================================================================
      * COPYBOOK : ADJB07KQ - IBERIA1BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB07KQ.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(12).
           05  ADJB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-TREATY-REF            PIC X(12).
           05  ADJB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJB-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJB-PORT-OF-LOADING       PIC X(5).
           05  ADJB-QUANTITY              PIC S9(9) COMP.
           05  ADJB-VOYAGE-REF            PIC X(16).
           05  ADJB-FILLER          PIC X(18).
