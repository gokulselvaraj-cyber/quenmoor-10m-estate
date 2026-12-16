      * ==================================================================
      * COPYBOOK : LIMB00D2 - BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB00D2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(10).
           05  LIMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-QUANTITY              PIC S9(9) COMP.
           05  LIMB-CARGO-CLASS           PIC X(4).
           05  LIMB-STATUS-CODE           PIC X(3).
           05  LIMB-VESSEL-NAME           PIC X(40).
           05  LIMB-COUNTRY-CODE          PIC X(2).
           05  LIMB-PRIORITY              PIC S9(9) COMP.
           05  LIMB-FILLER          PIC X(30).
