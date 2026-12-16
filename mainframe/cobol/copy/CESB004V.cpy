      * ==================================================================
      * COPYBOOK : CESB004V - BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB004V.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESB-REMARKS               PIC X(120).
           05  CESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESB-UPDATED-TS            PIC X(26).
           05  CESB-CREATED-TS            PIC X(26).
           05  CESB-LIEN-FLAG             PIC X.
           05  CESB-CARGO-CLASS           PIC X(4).
           05  CESB-PERIL-CODE            PIC X(4).
           05  CESB-STATUS-CODE           PIC X(3).
           05  CESB-EFFECTIVE-DATE        PIC 9(8).
           05  CESB-EFFECTIVE-DATE-R REDEFINES CESB-EFFECTIVE-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-QUANTITY              PIC S9(9) COMP.
           05  CESB-VESSEL-NAME           PIC X(40).
           05  CESB-FILLER          PIC X(23).
