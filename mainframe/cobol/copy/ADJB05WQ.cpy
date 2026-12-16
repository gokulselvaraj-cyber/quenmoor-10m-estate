      * ==================================================================
      * COPYBOOK : ADJB05WQ - APAC1BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB05WQ.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(16).
           05  ADJB-CARGO-CLASS           PIC X(4).
           05  ADJB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJB-QUANTITY              PIC S9(9) COMP.
           05  ADJB-PORT-OF-LOADING       PIC X(5).
           05  ADJB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJB-UPDATED-TS            PIC X(26).
           05  ADJB-INSURED-NAME          PIC X(60).
           05  ADJB-EXPIRY-DATE           PIC 9(8).
           05  ADJB-EXPIRY-DATE-R REDEFINES ADJB-EXPIRY-DATE.
               10  ADJB-YYYY  PIC 9(4).
               10  ADJB-MM    PIC 99.
               10  ADJB-DD    PIC 99.
           05  ADJB-VOYAGE-REF            PIC X(16).
           05  ADJB-LINE-COUNT            PIC S9(9) COMP.
           05  ADJB-FILLER          PIC X(18).
