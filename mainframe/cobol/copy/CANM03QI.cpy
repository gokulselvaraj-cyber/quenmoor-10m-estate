      * ==================================================================
      * COPYBOOK : CANM03QI - GULF MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM03QI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(12).
           05  CANM-PERIL-CODE            PIC X(4).
           05  CANM-COUNTRY-CODE          PIC X(2).
           05  CANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANM-STATUS-CODE           PIC X(3).
           05  CANM-INSURED-NAME          PIC X(60).
           05  CANM-CURRENCY-CODE         PIC X(3).
           05  CANM-CREATED-BY            PIC X(12).
           05  CANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANM-CARGO-CLASS           PIC X(4).
           05  CANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANM-CONTACT-EMAIL         PIC X(80).
           05  CANM-CREATED-TS            PIC X(26).
           05  CANM-FILLER          PIC X(34).
