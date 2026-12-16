      * ==================================================================
      * COPYBOOK : CERO078N - IBERIA1OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO078N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(10).
           05  CERO-VESSEL-NAME           PIC X(40).
           05  CERO-TREATY-REF            PIC X(12).
           05  CERO-QUANTITY              PIC S9(9) COMP.
           05  CERO-CARGO-CLASS           PIC X(4).
           05  CERO-VOYAGE-REF            PIC X(16).
           05  CERO-EXPIRY-DATE           PIC 9(8).
           05  CERO-EXPIRY-DATE-R REDEFINES CERO-EXPIRY-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERO-STATUS-CODE           PIC X(3).
           05  CERO-CONTACT-EMAIL         PIC X(80).
           05  CERO-UPDATED-TS            PIC X(26).
           05  CERO-FILLER          PIC X(39).
