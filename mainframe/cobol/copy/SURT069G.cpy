      * ==================================================================
      * COPYBOOK : SURT069G - AMER1TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT069G.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(16).
           05  SURT-BROKER-REF            PIC X(14).
           05  SURT-APPROVED-FLAG         PIC X.
           05  SURT-SURVEYOR-REF          PIC X(12).
           05  SURT-SETTLEMENT-DATE       PIC 9(8).
           05  SURT-SETTLEMENT-DATE-R REDEFINES SURT-SETTLEMENT-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-CARGO-CLASS           PIC X(4).
           05  SURT-PORT-OF-LOADING       PIC X(5).
           05  SURT-QUANTITY              PIC S9(9) COMP.
           05  SURT-CANCELLED-FLAG        PIC X.
           05  SURT-REMARKS               PIC X(120).
           05  SURT-VESSEL-NAME           PIC X(40).
           05  SURT-FILLER          PIC X(20).
