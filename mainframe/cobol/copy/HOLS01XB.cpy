      * ==================================================================
      * COPYBOOK : HOLS01XB - AMER STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS01XB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(10).
           05  HOLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLS-CONTACT-EMAIL         PIC X(80).
           05  HOLS-VESSEL-NAME           PIC X(40).
           05  HOLS-APPROVED-FLAG         PIC X.
           05  HOLS-CANCELLED-FLAG        PIC X.
           05  HOLS-PORT-OF-LOADING       PIC X(5).
           05  HOLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLS-SURVEYOR-REF          PIC X(12).
           05  HOLS-CARGO-CLASS           PIC X(4).
           05  HOLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-SETTLEMENT-DATE       PIC 9(8).
           05  HOLS-SETTLEMENT-DATE-R REDEFINES HOLS-SETTLEMENT-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-FILLER          PIC X(39).
