      * ==================================================================
      * COPYBOOK : CURH04DF - BALTIC HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH04DF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-CARGO-CLASS           PIC X(4).
           05  CURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURH-APPROVED-FLAG         PIC X.
           05  CURH-LINE-COUNT            PIC S9(9) COMP.
           05  CURH-CREATED-TS            PIC X(26).
           05  CURH-BROKER-REF            PIC X(14).
           05  CURH-COUNTRY-CODE          PIC X(2).
           05  CURH-CONTACT-EMAIL         PIC X(80).
           05  CURH-FILLER          PIC X(19).
