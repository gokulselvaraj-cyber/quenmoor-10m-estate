      * ==================================================================
      * COPYBOOK : SHII030M - IBERIA INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII030M.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(16).
           05  SHII-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHII-LINE-COUNT            PIC S9(9) COMP.
           05  SHII-PORT-OF-LOADING       PIC X(5).
           05  SHII-REMARKS               PIC X(120).
           05  SHII-CARGO-CLASS           PIC X(4).
           05  SHII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHII-CANCELLED-FLAG        PIC X.
           05  SHII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-BROKER-REF            PIC X(14).
           05  SHII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHII-PRIORITY              PIC S9(9) COMP.
           05  SHII-FILLER          PIC X(38).
