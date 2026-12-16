      * ==================================================================
      * COPYBOOK : ACCC05OM - APAC1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC05OM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(12).
           05  ACCC-CANCELLED-FLAG        PIC X.
           05  ACCC-BROKER-REF            PIC X(14).
           05  ACCC-REMARKS               PIC X(120).
           05  ACCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCC-PORT-OF-LOADING       PIC X(5).
           05  ACCC-VESSEL-NAME           PIC X(40).
           05  ACCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-FILLER          PIC X(38).
