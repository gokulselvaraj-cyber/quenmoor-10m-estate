      * ==================================================================
      * COPYBOOK : QUOT05SE - APAC1TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT05SE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(10).
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-EFFECTIVE-DATE        PIC 9(8).
           05  QUOT-EFFECTIVE-DATE-R REDEFINES QUOT-EFFECTIVE-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-CURRENCY-CODE         PIC X(3).
           05  QUOT-STATUS-CODE           PIC X(3).
           05  QUOT-SURVEYOR-REF          PIC X(12).
           05  QUOT-CONTACT-EMAIL         PIC X(80).
           05  QUOT-CARGO-CLASS           PIC X(4).
           05  QUOT-FILLER          PIC X(30).
