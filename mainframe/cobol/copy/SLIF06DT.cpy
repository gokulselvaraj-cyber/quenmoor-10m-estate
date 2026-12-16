      * ==================================================================
      * COPYBOOK : SLIF06DT - AMER1FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF06DT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(10).
           05  SLIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIF-EXPIRY-DATE           PIC 9(8).
           05  SLIF-EXPIRY-DATE-R REDEFINES SLIF-EXPIRY-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIF-VESSEL-NAME           PIC X(40).
           05  SLIF-QUANTITY              PIC S9(9) COMP.
           05  SLIF-REMARKS               PIC X(120).
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIF-FILLER          PIC X(33).
