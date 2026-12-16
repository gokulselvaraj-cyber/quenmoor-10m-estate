      * ==================================================================
      * COPYBOOK : CEST03XJ - BALTIC TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST03XJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(16).
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-BROKER-REF            PIC X(14).
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-VOYAGE-REF            PIC X(16).
           05  CEST-CREATED-BY            PIC X(12).
           05  CEST-PORT-OF-LOADING       PIC X(5).
           05  CEST-EFFECTIVE-DATE        PIC 9(8).
           05  CEST-EFFECTIVE-DATE-R REDEFINES CEST-EFFECTIVE-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-INSURED-NAME          PIC X(60).
           05  CEST-PERIL-CODE            PIC X(4).
           05  CEST-SURVEYOR-REF          PIC X(12).
           05  CEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CEST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CEST-FILLER          PIC X(23).
