      * ==================================================================
      * COPYBOOK : SHIC00NM - EMEA CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC00NM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(12).
           05  SHIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIC-QUANTITY              PIC S9(9) COMP.
           05  SHIC-BROKER-REF            PIC X(14).
           05  SHIC-CREATED-TS            PIC X(26).
           05  SHIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIC-FILLER          PIC X(26).
