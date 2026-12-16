      * ==================================================================
      * COPYBOOK : SHIS05AA - EMEA1STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS05AA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-CARGO-CLASS           PIC X(4).
           05  SHIS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-VESSEL-NAME           PIC X(40).
           05  SHIS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIS-FILLER          PIC X(26).
