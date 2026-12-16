      * ==================================================================
      * COPYBOOK : INCC05JD - EMEA1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC05JD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(16).
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-STATUS-CODE           PIC X(3).
           05  INCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-COUNTRY-CODE          PIC X(2).
           05  INCC-EXPIRY-DATE           PIC 9(8).
           05  INCC-EXPIRY-DATE-R REDEFINES INCC-EXPIRY-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-BROKER-REF            PIC X(14).
           05  INCC-FILLER          PIC X(17).
