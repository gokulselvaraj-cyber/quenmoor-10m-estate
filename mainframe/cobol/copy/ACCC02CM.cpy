      * ==================================================================
      * COPYBOOK : ACCC02CM - NORDIC CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC02CM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(12).
           05  ACCC-INSURED-NAME          PIC X(60).
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-COUNTRY-CODE          PIC X(2).
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-BROKER-REF            PIC X(14).
           05  ACCC-SURVEYOR-REF          PIC X(12).
           05  ACCC-CANCELLED-FLAG        PIC X.
           05  ACCC-CREATED-TS            PIC X(26).
           05  ACCC-VOYAGE-REF            PIC X(16).
           05  ACCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCC-CONTACT-EMAIL         PIC X(80).
           05  ACCC-FILLER          PIC X(38).
