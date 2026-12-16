      * ==================================================================
      * COPYBOOK : ADJT07HE - IBERIA1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT07HE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(12).
           05  ADJT-BROKER-REF            PIC X(14).
           05  ADJT-VESSEL-NAME           PIC X(40).
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-APPROVED-FLAG         PIC X.
           05  ADJT-PERIL-CODE            PIC X(4).
           05  ADJT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJT-STATUS-CODE           PIC X(3).
           05  ADJT-CREATED-TS            PIC X(26).
           05  ADJT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJT-FILLER          PIC X(18).
