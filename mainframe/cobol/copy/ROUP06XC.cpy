      * ==================================================================
      * COPYBOOK : ROUP06XC - NORDIC1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP06XC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(12).
           05  ROUP-QUANTITY              PIC S9(9) COMP.
           05  ROUP-APPROVED-FLAG         PIC X.
           05  ROUP-TREATY-REF            PIC X(12).
           05  ROUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-CREATED-TS            PIC X(26).
           05  ROUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUP-SURVEYOR-REF          PIC X(12).
           05  ROUP-REMARKS               PIC X(120).
           05  ROUP-CREATED-BY            PIC X(12).
           05  ROUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUP-FILLER          PIC X(16).
