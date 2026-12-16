      * ==================================================================
      * COPYBOOK : CONM043M - BALTIC MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM043M.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-EFFECTIVE-DATE        PIC 9(8).
           05  CONM-EFFECTIVE-DATE-R REDEFINES CONM-EFFECTIVE-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-CURRENCY-CODE         PIC X(3).
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-SURVEYOR-REF          PIC X(12).
           05  CONM-CARGO-CLASS           PIC X(4).
           05  CONM-TREATY-REF            PIC X(12).
           05  CONM-CANCELLED-FLAG        PIC X.
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(26).
