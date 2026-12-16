      * ==================================================================
      * COPYBOOK : LIMB06H2 - AMER1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB06H2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(10).
           05  LIMB-INSURED-NAME          PIC X(60).
           05  LIMB-CREATED-TS            PIC X(26).
           05  LIMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-CARGO-CLASS           PIC X(4).
           05  LIMB-CONTACT-EMAIL         PIC X(80).
           05  LIMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMB-VESSEL-NAME           PIC X(40).
           05  LIMB-TREATY-REF            PIC X(12).
           05  LIMB-CREATED-BY            PIC X(12).
           05  LIMB-FILLER          PIC X(30).
