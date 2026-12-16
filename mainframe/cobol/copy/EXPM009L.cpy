      * ==================================================================
      * COPYBOOK : EXPM009L - MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM009L.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-CURRENCY-CODE         PIC X(3).
           05  EXPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-CREATED-TS            PIC X(26).
           05  EXPM-SETTLEMENT-DATE       PIC 9(8).
           05  EXPM-SETTLEMENT-DATE-R REDEFINES EXPM-SETTLEMENT-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-QUANTITY              PIC S9(9) COMP.
           05  EXPM-LIEN-FLAG             PIC X.
           05  EXPM-CARGO-CLASS           PIC X(4).
           05  EXPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPM-FILLER          PIC X(25).
