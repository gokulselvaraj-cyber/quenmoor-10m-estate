      * ==================================================================
      * COPYBOOK : ACCC00OM - EMEA CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC00OM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(10).
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-PRIORITY              PIC S9(9) COMP.
           05  ACCC-VESSEL-NAME           PIC X(40).
           05  ACCC-BROKER-REF            PIC X(14).
           05  ACCC-CREATED-TS            PIC X(26).
           05  ACCC-INSURED-NAME          PIC X(60).
           05  ACCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-FILLER          PIC X(38).
