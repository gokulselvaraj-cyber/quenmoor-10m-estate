      * ==================================================================
      * COPYBOOK : ROUF07PO - IBERIA1FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF07PO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(12).
           05  ROUF-STATUS-CODE           PIC X(3).
           05  ROUF-UPDATED-TS            PIC X(26).
           05  ROUF-SETTLEMENT-DATE       PIC 9(8).
           05  ROUF-SETTLEMENT-DATE-R REDEFINES ROUF-SETTLEMENT-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-BROKER-REF            PIC X(14).
           05  ROUF-INSURED-NAME          PIC X(60).
           05  ROUF-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-CANCELLED-FLAG        PIC X.
           05  ROUF-APPROVED-FLAG         PIC X.
           05  ROUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUF-FILLER          PIC X(28).
