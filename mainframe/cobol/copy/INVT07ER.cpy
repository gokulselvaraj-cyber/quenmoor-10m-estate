      * ==================================================================
      * COPYBOOK : INVT07ER - IBERIA1TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT07ER.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(10).
           05  INVT-QUANTITY              PIC S9(9) COMP.
           05  INVT-CREATED-TS            PIC X(26).
           05  INVT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVT-CANCELLED-FLAG        PIC X.
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVT-STATUS-CODE           PIC X(3).
           05  INVT-TREATY-REF            PIC X(12).
           05  INVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVT-APPROVED-FLAG         PIC X.
           05  INVT-FILLER          PIC X(19).
