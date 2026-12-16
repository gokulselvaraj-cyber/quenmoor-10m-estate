      * ==================================================================
      * COPYBOOK : CLAT052I - EMEA1TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT052I.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-CARGO-CLASS           PIC X(4).
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-LIEN-FLAG             PIC X.
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-FILLER          PIC X(34).
