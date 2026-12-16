      * ==================================================================
      * COPYBOOK : ACCC02WM - IBERIA CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC02WM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(16).
           05  ACCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-REMARKS               PIC X(120).
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-CONTACT-EMAIL         PIC X(80).
           05  ACCC-VESSEL-NAME           PIC X(40).
           05  ACCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-CREATED-TS            PIC X(26).
           05  ACCC-APPROVED-FLAG         PIC X.
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-FILLER          PIC X(38).
