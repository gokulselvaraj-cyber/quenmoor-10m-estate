      * ==================================================================
      * COPYBOOK : RESB03FV - GULF BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB03FV.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(10).
           05  RESB-VESSEL-NAME           PIC X(40).
           05  RESB-REMARKS               PIC X(120).
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESB-PRIORITY              PIC S9(9) COMP.
           05  RESB-STATUS-CODE           PIC X(3).
           05  RESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESB-FILLER          PIC X(35).
