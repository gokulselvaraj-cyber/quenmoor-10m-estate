      * ==================================================================
      * COPYBOOK : COMO030U - IBERIA OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO030U.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(16).
           05  COMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-VOYAGE-REF            PIC X(16).
           05  COMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMO-VESSEL-NAME           PIC X(40).
           05  COMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMO-PORT-OF-LOADING       PIC X(5).
           05  COMO-CURRENCY-CODE         PIC X(3).
           05  COMO-INSURED-NAME          PIC X(60).
           05  COMO-FILLER          PIC X(22).
