      * ==================================================================
      * COPYBOOK : BORS03NX - GULF STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS03NX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(16).
           05  BORS-STATUS-CODE           PIC X(3).
           05  BORS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-BROKER-REF            PIC X(14).
           05  BORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-CREATED-TS            PIC X(26).
           05  BORS-QUANTITY              PIC S9(9) COMP.
           05  BORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORS-FILLER          PIC X(37).
