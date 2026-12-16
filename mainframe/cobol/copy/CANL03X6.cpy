      * ==================================================================
      * COPYBOOK : CANL03X6 - BALTIC LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL03X6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(16).
           05  CANL-CREATED-TS            PIC X(26).
           05  CANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANL-TREATY-REF            PIC X(12).
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-VESSEL-NAME           PIC X(40).
           05  CANL-PRIORITY              PIC S9(9) COMP.
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANL-STATUS-CODE           PIC X(3).
           05  CANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-FILLER          PIC X(34).
