      * ==================================================================
      * COPYBOOK : SLIF00TT - EMEA FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF00TT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(16).
           05  SLIF-CREATED-BY            PIC X(12).
           05  SLIF-COUNTRY-CODE          PIC X(2).
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIF-TREATY-REF            PIC X(12).
           05  SLIF-FILLER          PIC X(33).
