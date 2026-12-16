      * ==================================================================
      * COPYBOOK : PORC04D2 - BALTIC CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC04D2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-STATUS-CODE           PIC X(3).
           05  PORC-TREATY-REF            PIC X(12).
           05  PORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORC-COUNTRY-CODE          PIC X(2).
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-BROKER-REF            PIC X(14).
           05  PORC-FILLER          PIC X(30).
