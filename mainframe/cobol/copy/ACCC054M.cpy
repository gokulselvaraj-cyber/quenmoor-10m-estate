      * ==================================================================
      * COPYBOOK : ACCC054M - EMEA1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC054M.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(12).
           05  ACCC-CARGO-CLASS           PIC X(4).
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-CANCELLED-FLAG        PIC X.
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-SURVEYOR-REF          PIC X(12).
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCC-PORT-OF-LOADING       PIC X(5).
           05  ACCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-FILLER          PIC X(38).
