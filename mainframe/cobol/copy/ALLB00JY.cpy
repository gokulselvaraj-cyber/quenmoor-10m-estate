      * ==================================================================
      * COPYBOOK : ALLB00JY - BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB00JY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(12).
           05  ALLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLB-SURVEYOR-REF          PIC X(12).
           05  ALLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-CREATED-TS            PIC X(26).
           05  ALLB-PRIORITY              PIC S9(9) COMP.
           05  ALLB-CREATED-BY            PIC X(12).
           05  ALLB-CONTACT-EMAIL         PIC X(80).
           05  ALLB-CARGO-CLASS           PIC X(4).
           05  ALLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLB-FILLER          PIC X(38).
