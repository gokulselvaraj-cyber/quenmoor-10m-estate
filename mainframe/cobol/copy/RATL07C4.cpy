      * ==================================================================
      * COPYBOOK : RATL07C4 - IBERIA1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL07C4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(16).
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-CARGO-CLASS           PIC X(4).
           05  RATL-CANCELLED-FLAG        PIC X.
           05  RATL-STATUS-CODE           PIC X(3).
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-EXPIRY-DATE           PIC 9(8).
           05  RATL-EXPIRY-DATE-R REDEFINES RATL-EXPIRY-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATL-VESSEL-NAME           PIC X(40).
           05  RATL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATL-CONTACT-EMAIL         PIC X(80).
           05  RATL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
