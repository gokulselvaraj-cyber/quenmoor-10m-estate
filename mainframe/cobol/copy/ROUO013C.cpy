      * ==================================================================
      * COPYBOOK : ROUO013C - EMEA OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO013C.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(12).
           05  ROUO-VESSEL-NAME           PIC X(40).
           05  ROUO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUO-APPROVED-FLAG         PIC X.
           05  ROUO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUO-REMARKS               PIC X(120).
           05  ROUO-EXPIRY-DATE           PIC 9(8).
           05  ROUO-EXPIRY-DATE-R REDEFINES ROUO-EXPIRY-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUO-TREATY-REF            PIC X(12).
           05  ROUO-CREATED-TS            PIC X(26).
           05  ROUO-CARGO-CLASS           PIC X(4).
           05  ROUO-FILLER          PIC X(16).
