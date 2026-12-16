      * ==================================================================
      * COPYBOOK : CANL0516 - EMEA1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0516.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(12).
           05  CANL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANL-LINE-COUNT            PIC S9(9) COMP.
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-REMARKS               PIC X(120).
           05  CANL-BROKER-REF            PIC X(14).
           05  CANL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANL-CREATED-BY            PIC X(12).
           05  CANL-COUNTRY-CODE          PIC X(2).
           05  CANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANL-FILLER          PIC X(34).
