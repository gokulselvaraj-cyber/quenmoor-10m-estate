      * ==================================================================
      * COPYBOOK : SHIC05NM - APAC1CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC05NM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(10).
           05  SHIC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIC-BROKER-REF            PIC X(14).
           05  SHIC-APPROVED-FLAG         PIC X.
           05  SHIC-EFFECTIVE-DATE        PIC 9(8).
           05  SHIC-EFFECTIVE-DATE-R REDEFINES SHIC-EFFECTIVE-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-QUANTITY              PIC S9(9) COMP.
           05  SHIC-PORT-OF-LOADING       PIC X(5).
           05  SHIC-REMARKS               PIC X(120).
           05  SHIC-STATUS-CODE           PIC X(3).
           05  SHIC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIC-LIEN-FLAG             PIC X.
           05  SHIC-FILLER          PIC X(26).
