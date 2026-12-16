      * ==================================================================
      * COPYBOOK : LINC06ZI - NORDIC1CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC06ZI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINC-COUNTRY-CODE          PIC X(2).
           05  LINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINC-SURVEYOR-REF          PIC X(12).
           05  LINC-BROKER-REF            PIC X(14).
           05  LINC-EFFECTIVE-DATE        PIC 9(8).
           05  LINC-EFFECTIVE-DATE-R REDEFINES LINC-EFFECTIVE-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-CREATED-TS            PIC X(26).
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-PORT-OF-LOADING       PIC X(5).
           05  LINC-INSURED-NAME          PIC X(60).
           05  LINC-FILLER          PIC X(22).
