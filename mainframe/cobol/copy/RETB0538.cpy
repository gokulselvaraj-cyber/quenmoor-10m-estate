      * ==================================================================
      * COPYBOOK : RETB0538 - EMEA1BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB0538.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(10).
           05  RETB-QUANTITY              PIC S9(9) COMP.
           05  RETB-CURRENCY-CODE         PIC X(3).
           05  RETB-CREATED-TS            PIC X(26).
           05  RETB-STATUS-CODE           PIC X(3).
           05  RETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETB-CARGO-CLASS           PIC X(4).
           05  RETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-PORT-OF-DISCHARGE     PIC X(5).
           05  RETB-PORT-OF-LOADING       PIC X(5).
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-VESSEL-NAME           PIC X(40).
           05  RETB-FILLER          PIC X(36).
