      * ==================================================================
      * COPYBOOK : INSS032M - IBERIA STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS032M.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-STATUS-CODE           PIC X(3).
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-FILLER          PIC X(38).
