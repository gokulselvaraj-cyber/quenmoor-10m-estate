      * ==================================================================
      * COPYBOOK : CURI000R - INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI000R.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-EFFECTIVE-DATE        PIC 9(8).
           05  CURI-EFFECTIVE-DATE-R REDEFINES CURI-EFFECTIVE-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-CURRENCY-CODE         PIC X(3).
           05  CURI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURI-CONTACT-EMAIL         PIC X(80).
           05  CURI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURI-CREATED-TS            PIC X(26).
           05  CURI-SURVEYOR-REF          PIC X(12).
           05  CURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURI-FILLER          PIC X(19).
