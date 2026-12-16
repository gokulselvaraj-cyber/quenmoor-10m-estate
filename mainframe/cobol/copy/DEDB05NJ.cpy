      * ==================================================================
      * COPYBOOK : DEDB05NJ - APAC1BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB05NJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(12).
           05  DEDB-SURVEYOR-REF          PIC X(12).
           05  DEDB-VESSEL-NAME           PIC X(40).
           05  DEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDB-CREATED-BY            PIC X(12).
           05  DEDB-EXPIRY-DATE           PIC 9(8).
           05  DEDB-EXPIRY-DATE-R REDEFINES DEDB-EXPIRY-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-CONTACT-EMAIL         PIC X(80).
           05  DEDB-CARGO-CLASS           PIC X(4).
           05  DEDB-CURRENCY-CODE         PIC X(3).
           05  DEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDB-PORT-OF-LOADING       PIC X(5).
           05  DEDB-EFFECTIVE-DATE        PIC 9(8).
           05  DEDB-EFFECTIVE-DATE-R REDEFINES DEDB-EFFECTIVE-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-FILLER          PIC X(23).
