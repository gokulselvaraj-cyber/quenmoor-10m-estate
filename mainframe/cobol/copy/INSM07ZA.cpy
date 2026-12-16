      * ==================================================================
      * COPYBOOK : INSM07ZA - GULF1MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM07ZA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(38).
