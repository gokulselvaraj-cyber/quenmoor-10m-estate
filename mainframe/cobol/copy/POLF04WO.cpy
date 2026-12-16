      * ==================================================================
      * COPYBOOK : POLF04WO - LEVANT FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF04WO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(10).
           05  POLF-CARGO-CLASS           PIC X(4).
           05  POLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-BROKER-REF            PIC X(14).
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-EFFECTIVE-DATE        PIC 9(8).
           05  POLF-EFFECTIVE-DATE-R REDEFINES POLF-EFFECTIVE-DATE.
               10  POLF-YYYY  PIC 9(4).
               10  POLF-MM    PIC 99.
               10  POLF-DD    PIC 99.
           05  POLF-PORT-OF-LOADING       PIC X(5).
           05  POLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLF-COUNTRY-CODE          PIC X(2).
           05  POLF-FILLER          PIC X(16).
