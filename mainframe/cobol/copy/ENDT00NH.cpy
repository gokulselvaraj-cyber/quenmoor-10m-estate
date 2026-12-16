      * ==================================================================
      * COPYBOOK : ENDT00NH - EMEA TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT00NH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDT-VESSEL-NAME           PIC X(40).
           05  ENDT-REMARKS               PIC X(120).
           05  ENDT-PERIL-CODE            PIC X(4).
           05  ENDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDT-CURRENCY-CODE         PIC X(3).
           05  ENDT-UPDATED-TS            PIC X(26).
           05  ENDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDT-CARGO-CLASS           PIC X(4).
           05  ENDT-BROKER-REF            PIC X(14).
           05  ENDT-FILLER          PIC X(21).
