      * ==================================================================
      * COPYBOOK : CANH034U - IBERIA HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH034U.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(16).
           05  CANH-UPDATED-TS            PIC X(26).
           05  CANH-QUANTITY              PIC S9(9) COMP.
           05  CANH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANH-PRIORITY              PIC S9(9) COMP.
           05  CANH-CREATED-TS            PIC X(26).
           05  CANH-VESSEL-NAME           PIC X(40).
           05  CANH-PORT-OF-DISCHARGE     PIC X(5).
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-FILLER          PIC X(22).
