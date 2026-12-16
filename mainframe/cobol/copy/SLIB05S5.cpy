      * ==================================================================
      * COPYBOOK : SLIB05S5 - APAC1BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB05S5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIB-QUANTITY              PIC S9(9) COMP.
           05  SLIB-CARGO-CLASS           PIC X(4).
           05  SLIB-PRIORITY              PIC S9(9) COMP.
           05  SLIB-CREATED-TS            PIC X(26).
           05  SLIB-STATUS-CODE           PIC X(3).
           05  SLIB-TREATY-REF            PIC X(12).
           05  SLIB-CONTACT-EMAIL         PIC X(80).
           05  SLIB-COUNTRY-CODE          PIC X(2).
           05  SLIB-INSURED-NAME          PIC X(60).
           05  SLIB-FILLER          PIC X(21).
