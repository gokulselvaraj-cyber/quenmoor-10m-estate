      * ==================================================================
      * COPYBOOK : INVT006R - TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT006R.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-QUANTITY              PIC S9(9) COMP.
           05  INVT-CREATED-TS            PIC X(26).
           05  INVT-LIEN-FLAG             PIC X.
           05  INVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-VESSEL-NAME           PIC X(40).
           05  INVT-APPROVED-FLAG         PIC X.
           05  INVT-FILLER          PIC X(19).
