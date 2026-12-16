      * ==================================================================
      * COPYBOOK : BINT02EG - NORDIC TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT02EG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(16).
           05  BINT-APPROVED-FLAG         PIC X.
           05  BINT-CARGO-CLASS           PIC X(4).
           05  BINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINT-CURRENCY-CODE         PIC X(3).
           05  BINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINT-CREATED-TS            PIC X(26).
           05  BINT-BROKER-REF            PIC X(14).
           05  BINT-QUANTITY              PIC S9(9) COMP.
           05  BINT-LIEN-FLAG             PIC X.
           05  BINT-CANCELLED-FLAG        PIC X.
           05  BINT-STATUS-CODE           PIC X(3).
           05  BINT-FILLER          PIC X(32).
