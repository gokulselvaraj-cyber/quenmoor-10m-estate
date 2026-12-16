      * ==================================================================
      * COPYBOOK : WARB011Z - EMEA BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB011Z.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(12).
           05  WARB-QUANTITY              PIC S9(9) COMP.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-REMARKS               PIC X(120).
           05  WARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARB-CARGO-CLASS           PIC X(4).
           05  WARB-EXPIRY-DATE           PIC 9(8).
           05  WARB-EXPIRY-DATE-R REDEFINES WARB-EXPIRY-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARB-SURVEYOR-REF          PIC X(12).
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARB-CREATED-BY            PIC X(12).
           05  WARB-CANCELLED-FLAG        PIC X.
           05  WARB-FILLER          PIC X(39).
