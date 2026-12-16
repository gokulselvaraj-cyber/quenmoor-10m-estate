      * ==================================================================
      * COPYBOOK : QUOP0412 - BALTIC PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP0412.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(12).
           05  QUOP-EXPIRY-DATE           PIC 9(8).
           05  QUOP-EXPIRY-DATE-R REDEFINES QUOP-EXPIRY-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOP-APPROVED-FLAG         PIC X.
           05  QUOP-CURRENCY-CODE         PIC X(3).
           05  QUOP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOP-COUNTRY-CODE          PIC X(2).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-FILLER          PIC X(30).
