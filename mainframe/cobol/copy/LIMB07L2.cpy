      * ==================================================================
      * COPYBOOK : LIMB07L2 - IBERIA1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB07L2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(12).
           05  LIMB-SETTLEMENT-DATE       PIC 9(8).
           05  LIMB-SETTLEMENT-DATE-R REDEFINES LIMB-SETTLEMENT-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-SURVEYOR-REF          PIC X(12).
           05  LIMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-LINE-COUNT            PIC S9(9) COMP.
           05  LIMB-CARGO-CLASS           PIC X(4).
           05  LIMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMB-CURRENCY-CODE         PIC X(3).
           05  LIMB-TREATY-REF            PIC X(12).
           05  LIMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMB-FILLER          PIC X(30).
