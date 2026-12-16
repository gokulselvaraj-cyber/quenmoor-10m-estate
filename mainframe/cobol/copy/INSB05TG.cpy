      * ==================================================================
      * COPYBOOK : INSB05TG - APAC1BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB05TG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(10).
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-FILLER          PIC X(20).
