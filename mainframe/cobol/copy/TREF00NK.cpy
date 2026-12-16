      * ==================================================================
      * COPYBOOK : TREF00NK - EMEA FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF00NK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(12).
           05  TREF-UPDATED-TS            PIC X(26).
           05  TREF-VESSEL-NAME           PIC X(40).
           05  TREF-COUNTRY-CODE          PIC X(2).
           05  TREF-CURRENCY-CODE         PIC X(3).
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-QUANTITY              PIC S9(9) COMP.
           05  TREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREF-REMARKS               PIC X(120).
           05  TREF-CANCELLED-FLAG        PIC X.
           05  TREF-CREATED-TS            PIC X(26).
           05  TREF-FILLER          PIC X(24).
