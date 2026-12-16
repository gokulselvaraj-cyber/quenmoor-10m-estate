      * ==================================================================
      * COPYBOOK : CARO03HW - GULF OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO03HW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(10).
           05  CARO-TREATY-REF            PIC X(12).
           05  CARO-QUANTITY              PIC S9(9) COMP.
           05  CARO-REMARKS               PIC X(120).
           05  CARO-APPROVED-FLAG         PIC X.
           05  CARO-CARGO-CLASS           PIC X(4).
           05  CARO-PRIORITY              PIC S9(9) COMP.
           05  CARO-LINE-COUNT            PIC S9(9) COMP.
           05  CARO-UPDATED-TS            PIC X(26).
           05  CARO-CREATED-BY            PIC X(12).
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-BROKER-REF            PIC X(14).
           05  CARO-FILLER          PIC X(36).
