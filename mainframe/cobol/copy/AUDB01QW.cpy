      * ==================================================================
      * COPYBOOK : AUDB01QW - AMER BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB01QW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(12).
           05  AUDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDB-CARGO-CLASS           PIC X(4).
           05  AUDB-EXPIRY-DATE           PIC 9(8).
           05  AUDB-EXPIRY-DATE-R REDEFINES AUDB-EXPIRY-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-QUANTITY              PIC S9(9) COMP.
           05  AUDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDB-VESSEL-NAME           PIC X(40).
           05  AUDB-PERIL-CODE            PIC X(4).
           05  AUDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-CREATED-TS            PIC X(26).
           05  AUDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-FILLER          PIC X(24).
