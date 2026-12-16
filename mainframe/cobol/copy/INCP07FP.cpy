      * ==================================================================
      * COPYBOOK : INCP07FP - IBERIA1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP07FP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(10).
           05  INCP-EXPIRY-DATE           PIC 9(8).
           05  INCP-EXPIRY-DATE-R REDEFINES INCP-EXPIRY-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-COUNTRY-CODE          PIC X(2).
           05  INCP-CURRENCY-CODE         PIC X(3).
           05  INCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCP-TREATY-REF            PIC X(12).
           05  INCP-UPDATED-TS            PIC X(26).
           05  INCP-CARGO-CLASS           PIC X(4).
           05  INCP-CONTACT-EMAIL         PIC X(80).
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCP-FILLER          PIC X(29).
