      * ==================================================================
      * COPYBOOK : STAC056L - EMEA1CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC056L.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(12).
           05  STAC-PRIORITY              PIC S9(9) COMP.
           05  STAC-TREATY-REF            PIC X(12).
           05  STAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAC-CREATED-TS            PIC X(26).
           05  STAC-BROKER-REF            PIC X(14).
           05  STAC-COUNTRY-CODE          PIC X(2).
           05  STAC-STATUS-CODE           PIC X(3).
           05  STAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-APPROVED-FLAG         PIC X.
           05  STAC-FILLER          PIC X(37).
