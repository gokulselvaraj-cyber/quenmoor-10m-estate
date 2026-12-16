      * ==================================================================
      * COPYBOOK : RENO01F5 - APAC OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO01F5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(12).
           05  RENO-INSURED-NAME          PIC X(60).
           05  RENO-CARGO-CLASS           PIC X(4).
           05  RENO-CREATED-BY            PIC X(12).
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-EFFECTIVE-DATE        PIC 9(8).
           05  RENO-EFFECTIVE-DATE-R REDEFINES RENO-EFFECTIVE-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-REMARKS               PIC X(120).
           05  RENO-COUNTRY-CODE          PIC X(2).
           05  RENO-PORT-OF-DISCHARGE     PIC X(5).
           05  RENO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENO-TREATY-REF            PIC X(12).
           05  RENO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-FILLER          PIC X(33).
