      * ==================================================================
      * COPYBOOK : ADJM0792 - IBERIA1MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM0792.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(10).
           05  ADJM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJM-VESSEL-NAME           PIC X(40).
           05  ADJM-PRIORITY              PIC S9(9) COMP.
           05  ADJM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJM-CARGO-CLASS           PIC X(4).
           05  ADJM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJM-SETTLEMENT-DATE       PIC 9(8).
           05  ADJM-SETTLEMENT-DATE-R REDEFINES ADJM-SETTLEMENT-DATE.
               10  ADJM-YYYY  PIC 9(4).
               10  ADJM-MM    PIC 99.
               10  ADJM-DD    PIC 99.
           05  ADJM-FILLER          PIC X(30).
