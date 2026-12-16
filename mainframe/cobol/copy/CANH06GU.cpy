      * ==================================================================
      * COPYBOOK : CANH06GU - AMER1HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH06GU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(16).
           05  CANH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANH-APPROVED-FLAG         PIC X.
           05  CANH-REMARKS               PIC X(120).
           05  CANH-CONTACT-EMAIL         PIC X(80).
           05  CANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANH-EFFECTIVE-DATE        PIC 9(8).
           05  CANH-EFFECTIVE-DATE-R REDEFINES CANH-EFFECTIVE-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-SURVEYOR-REF          PIC X(12).
           05  CANH-CARGO-CLASS           PIC X(4).
           05  CANH-FILLER          PIC X(22).
