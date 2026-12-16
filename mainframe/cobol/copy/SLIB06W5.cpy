      * ==================================================================
      * COPYBOOK : SLIB06W5 - NORDIC1BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB06W5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-INSURED-NAME          PIC X(60).
           05  SLIB-TREATY-REF            PIC X(12).
           05  SLIB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIB-STATUS-CODE           PIC X(3).
           05  SLIB-SURVEYOR-REF          PIC X(12).
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-FILLER          PIC X(21).
