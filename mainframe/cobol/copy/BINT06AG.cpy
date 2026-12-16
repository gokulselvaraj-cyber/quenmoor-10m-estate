      * ==================================================================
      * COPYBOOK : BINT06AG - AMER1TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT06AG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(16).
           05  BINT-SURVEYOR-REF          PIC X(12).
           05  BINT-UPDATED-TS            PIC X(26).
           05  BINT-VOYAGE-REF            PIC X(16).
           05  BINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINT-SETTLEMENT-DATE       PIC 9(8).
           05  BINT-SETTLEMENT-DATE-R REDEFINES BINT-SETTLEMENT-DATE.
               10  BINT-YYYY  PIC 9(4).
               10  BINT-MM    PIC 99.
               10  BINT-DD    PIC 99.
           05  BINT-STATUS-CODE           PIC X(3).
           05  BINT-VESSEL-NAME           PIC X(40).
           05  BINT-CONTACT-EMAIL         PIC X(80).
           05  BINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINT-EFFECTIVE-DATE        PIC 9(8).
           05  BINT-EFFECTIVE-DATE-R REDEFINES BINT-EFFECTIVE-DATE.
               10  BINT-YYYY  PIC 9(4).
               10  BINT-MM    PIC 99.
               10  BINT-DD    PIC 99.
           05  BINT-CREATED-BY            PIC X(12).
           05  BINT-FILLER          PIC X(32).
