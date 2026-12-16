      * ==================================================================
      * COPYBOOK : ACCH06AA - AMER1HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH06AA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCH-CONTACT-EMAIL         PIC X(80).
           05  ACCH-VESSEL-NAME           PIC X(40).
           05  ACCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCH-COUNTRY-CODE          PIC X(2).
           05  ACCH-CARGO-CLASS           PIC X(4).
           05  ACCH-STATUS-CODE           PIC X(3).
           05  ACCH-CREATED-TS            PIC X(26).
           05  ACCH-APPROVED-FLAG         PIC X.
           05  ACCH-FILLER          PIC X(26).
