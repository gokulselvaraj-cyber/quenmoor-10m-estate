      * ==================================================================
      * COPYBOOK : RECT00YZ - EMEA TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT00YZ.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-VESSEL-NAME           PIC X(40).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(27).
