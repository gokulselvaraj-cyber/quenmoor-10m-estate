      * ==================================================================
      * COPYBOOK : INSO02KS - NORDIC OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO02KS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-EXPIRY-DATE           PIC 9(8).
           05  INSO-EXPIRY-DATE-R REDEFINES INSO-EXPIRY-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-FILLER          PIC X(20).
