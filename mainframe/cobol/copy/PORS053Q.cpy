      * ==================================================================
      * COPYBOOK : PORS053Q - EMEA1STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS053Q.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(12).
           05  PORS-COUNTRY-CODE          PIC X(2).
           05  PORS-EXPIRY-DATE           PIC 9(8).
           05  PORS-EXPIRY-DATE-R REDEFINES PORS-EXPIRY-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORS-CREATED-BY            PIC X(12).
           05  PORS-SURVEYOR-REF          PIC X(12).
           05  PORS-STATUS-CODE           PIC X(3).
           05  PORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORS-CARGO-CLASS           PIC X(4).
           05  PORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORS-SETTLEMENT-DATE       PIC 9(8).
           05  PORS-SETTLEMENT-DATE-R REDEFINES PORS-SETTLEMENT-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-QUANTITY              PIC S9(9) COMP.
           05  PORS-FILLER          PIC X(30).
