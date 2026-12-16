      * ==================================================================
      * COPYBOOK : SHIC07VM - GULF1CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC07VM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(10).
           05  SHIC-UPDATED-TS            PIC X(26).
           05  SHIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIC-LINE-COUNT            PIC S9(9) COMP.
           05  SHIC-VOYAGE-REF            PIC X(16).
           05  SHIC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIC-CARGO-CLASS           PIC X(4).
           05  SHIC-VESSEL-NAME           PIC X(40).
           05  SHIC-PRIORITY              PIC S9(9) COMP.
           05  SHIC-CREATED-BY            PIC X(12).
           05  SHIC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIC-STATUS-CODE           PIC X(3).
           05  SHIC-FILLER          PIC X(26).
