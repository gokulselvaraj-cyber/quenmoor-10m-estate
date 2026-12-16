      * ==================================================================
      * COPYBOOK : RATC04A4 - BALTIC CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC04A4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(12).
           05  RATC-APPROVED-FLAG         PIC X.
           05  RATC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATC-COUNTRY-CODE          PIC X(2).
           05  RATC-BROKER-REF            PIC X(14).
           05  RATC-LIEN-FLAG             PIC X.
           05  RATC-PORT-OF-LOADING       PIC X(5).
           05  RATC-SETTLEMENT-DATE       PIC 9(8).
           05  RATC-SETTLEMENT-DATE-R REDEFINES RATC-SETTLEMENT-DATE.
               10  RATC-YYYY  PIC 9(4).
               10  RATC-MM    PIC 99.
               10  RATC-DD    PIC 99.
           05  RATC-FILLER          PIC X(20).
