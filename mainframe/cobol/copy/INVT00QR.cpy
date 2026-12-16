      * ==================================================================
      * COPYBOOK : INVT00QR - EMEA TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT00QR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(16).
           05  INVT-CANCELLED-FLAG        PIC X.
           05  INVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVT-QUANTITY              PIC S9(9) COMP.
           05  INVT-VESSEL-NAME           PIC X(40).
           05  INVT-LINE-COUNT            PIC S9(9) COMP.
           05  INVT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVT-CARGO-CLASS           PIC X(4).
           05  INVT-SURVEYOR-REF          PIC X(12).
           05  INVT-BROKER-REF            PIC X(14).
           05  INVT-FILLER          PIC X(19).
