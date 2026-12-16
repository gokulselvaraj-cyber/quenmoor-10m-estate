      * ==================================================================
      * COPYBOOK : CURT02FF - NORDIC TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT02FF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(12).
           05  CURT-CANCELLED-FLAG        PIC X.
           05  CURT-PERIL-CODE            PIC X(4).
           05  CURT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURT-COUNTRY-CODE          PIC X(2).
           05  CURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURT-BROKER-REF            PIC X(14).
           05  CURT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURT-CONTACT-EMAIL         PIC X(80).
           05  CURT-UPDATED-TS            PIC X(26).
           05  CURT-PRIORITY              PIC S9(9) COMP.
           05  CURT-QUANTITY              PIC S9(9) COMP.
           05  CURT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURT-FILLER          PIC X(19).
