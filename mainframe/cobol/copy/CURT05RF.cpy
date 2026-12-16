      * ==================================================================
      * COPYBOOK : CURT05RF - APAC1TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT05RF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(12).
           05  CURT-EXPIRY-DATE           PIC 9(8).
           05  CURT-EXPIRY-DATE-R REDEFINES CURT-EXPIRY-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURT-QUANTITY              PIC S9(9) COMP.
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-SURVEYOR-REF          PIC X(12).
           05  CURT-BROKER-REF            PIC X(14).
           05  CURT-APPROVED-FLAG         PIC X.
           05  CURT-CANCELLED-FLAG        PIC X.
           05  CURT-REMARKS               PIC X(120).
           05  CURT-FILLER          PIC X(19).
