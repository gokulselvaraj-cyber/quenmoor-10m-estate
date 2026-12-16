      * ==================================================================
      * COPYBOOK : JOUL06BE - AMER1LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL06BE.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(12).
           05  JOUL-EFFECTIVE-DATE        PIC 9(8).
           05  JOUL-EFFECTIVE-DATE-R REDEFINES JOUL-EFFECTIVE-DATE.
               10  JOUL-YYYY  PIC 9(4).
               10  JOUL-MM    PIC 99.
               10  JOUL-DD    PIC 99.
           05  JOUL-APPROVED-FLAG         PIC X.
           05  JOUL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUL-INSURED-NAME          PIC X(60).
           05  JOUL-CARGO-CLASS           PIC X(4).
           05  JOUL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUL-QUANTITY              PIC S9(9) COMP.
           05  JOUL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUL-CONTACT-EMAIL         PIC X(80).
           05  JOUL-VOYAGE-REF            PIC X(16).
           05  JOUL-BROKER-REF            PIC X(14).
           05  JOUL-CREATED-TS            PIC X(26).
           05  JOUL-FILLER          PIC X(18).
