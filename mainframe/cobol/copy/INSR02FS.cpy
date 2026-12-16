      * ==================================================================
      * COPYBOOK : INSR02FS - NORDIC REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR02FS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-VOYAGE-REF            PIC X(16).
           05  INSR-CARGO-CLASS           PIC X(4).
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-FILLER          PIC X(32).
