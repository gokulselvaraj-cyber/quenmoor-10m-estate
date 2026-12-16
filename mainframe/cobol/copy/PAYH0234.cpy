      * ==================================================================
      * COPYBOOK : PAYH0234 - AMER HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH0234.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-LIEN-FLAG             PIC X.
           05  PAYH-APPROVED-FLAG         PIC X.
           05  PAYH-CARGO-CLASS           PIC X(4).
           05  PAYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYH-EFFECTIVE-DATE        PIC 9(8).
           05  PAYH-EFFECTIVE-DATE-R REDEFINES PAYH-EFFECTIVE-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYH-STATUS-CODE           PIC X(3).
           05  PAYH-CANCELLED-FLAG        PIC X.
           05  PAYH-VESSEL-NAME           PIC X(40).
           05  PAYH-FILLER          PIC X(32).
