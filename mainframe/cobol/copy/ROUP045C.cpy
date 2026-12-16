      * ==================================================================
      * COPYBOOK : ROUP045C - BALTIC PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP045C.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(16).
           05  ROUP-CARGO-CLASS           PIC X(4).
           05  ROUP-EXPIRY-DATE           PIC 9(8).
           05  ROUP-EXPIRY-DATE-R REDEFINES ROUP-EXPIRY-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUP-STATUS-CODE           PIC X(3).
           05  ROUP-SURVEYOR-REF          PIC X(12).
           05  ROUP-BROKER-REF            PIC X(14).
           05  ROUP-CANCELLED-FLAG        PIC X.
           05  ROUP-COUNTRY-CODE          PIC X(2).
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-LINE-COUNT            PIC S9(9) COMP.
           05  ROUP-FILLER          PIC X(16).
