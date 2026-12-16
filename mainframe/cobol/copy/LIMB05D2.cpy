      * ==================================================================
      * COPYBOOK : LIMB05D2 - EMEA1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB05D2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-VOYAGE-REF            PIC X(16).
           05  LIMB-CANCELLED-FLAG        PIC X.
           05  LIMB-VESSEL-NAME           PIC X(40).
           05  LIMB-INSURED-NAME          PIC X(60).
           05  LIMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-REMARKS               PIC X(120).
           05  LIMB-TREATY-REF            PIC X(12).
           05  LIMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMB-STATUS-CODE           PIC X(3).
           05  LIMB-FILLER          PIC X(30).
