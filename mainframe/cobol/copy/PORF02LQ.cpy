      * ==================================================================
      * COPYBOOK : PORF02LQ - NORDIC FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF02LQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-COUNTRY-CODE          PIC X(2).
           05  PORF-SURVEYOR-REF          PIC X(12).
           05  PORF-VOYAGE-REF            PIC X(16).
           05  PORF-LINE-COUNT            PIC S9(9) COMP.
           05  PORF-SETTLEMENT-DATE       PIC 9(8).
           05  PORF-SETTLEMENT-DATE-R REDEFINES PORF-SETTLEMENT-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-INSURED-NAME          PIC X(60).
           05  PORF-FILLER          PIC X(30).
