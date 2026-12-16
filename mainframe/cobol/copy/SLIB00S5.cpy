      * ==================================================================
      * COPYBOOK : SLIB00S5 - EMEA BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB00S5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(10).
           05  SLIB-EXPIRY-DATE           PIC 9(8).
           05  SLIB-EXPIRY-DATE-R REDEFINES SLIB-EXPIRY-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-PERIL-CODE            PIC X(4).
           05  SLIB-REMARKS               PIC X(120).
           05  SLIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-CANCELLED-FLAG        PIC X.
           05  SLIB-CARGO-CLASS           PIC X(4).
           05  SLIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-FILLER          PIC X(21).
