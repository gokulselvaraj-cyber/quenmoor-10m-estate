      * ==================================================================
      * COPYBOOK : ACCC07CM - IBERIA1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC07CM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(10).
           05  ACCC-PERIL-CODE            PIC X(4).
           05  ACCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCC-SURVEYOR-REF          PIC X(12).
           05  ACCC-CONTACT-EMAIL         PIC X(80).
           05  ACCC-CANCELLED-FLAG        PIC X.
           05  ACCC-UPDATED-TS            PIC X(26).
           05  ACCC-CREATED-BY            PIC X(12).
           05  ACCC-FILLER          PIC X(38).
