      * ==================================================================
      * COPYBOOK : LIMC07Q2 - IBERIA1CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC07Q2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(10).
           05  LIMC-PRIORITY              PIC S9(9) COMP.
           05  LIMC-COUNTRY-CODE          PIC X(2).
           05  LIMC-EFFECTIVE-DATE        PIC 9(8).
           05  LIMC-EFFECTIVE-DATE-R REDEFINES LIMC-EFFECTIVE-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-QUANTITY              PIC S9(9) COMP.
           05  LIMC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMC-EXPIRY-DATE           PIC 9(8).
           05  LIMC-EXPIRY-DATE-R REDEFINES LIMC-EXPIRY-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-CREATED-BY            PIC X(12).
           05  LIMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMC-BROKER-REF            PIC X(14).
           05  LIMC-PORT-OF-LOADING       PIC X(5).
           05  LIMC-UPDATED-TS            PIC X(26).
           05  LIMC-FILLER          PIC X(18).
