      * ==================================================================
      * COPYBOOK : DOCT048C - BALTIC TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT048C.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(12).
           05  DOCT-REMARKS               PIC X(120).
           05  DOCT-STATUS-CODE           PIC X(3).
           05  DOCT-LINE-COUNT            PIC S9(9) COMP.
           05  DOCT-CARGO-CLASS           PIC X(4).
           05  DOCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-SURVEYOR-REF          PIC X(12).
           05  DOCT-EFFECTIVE-DATE        PIC 9(8).
           05  DOCT-EFFECTIVE-DATE-R REDEFINES DOCT-EFFECTIVE-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-COUNTRY-CODE          PIC X(2).
           05  DOCT-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCT-QUANTITY              PIC S9(9) COMP.
           05  DOCT-FILLER          PIC X(28).
