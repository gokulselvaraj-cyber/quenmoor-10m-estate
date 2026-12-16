      * ==================================================================
      * COPYBOOK : TREM0468 - BALTIC MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM0468.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-INSURED-NAME          PIC X(60).
           05  TREM-CARGO-CLASS           PIC X(4).
           05  TREM-CONTACT-EMAIL         PIC X(80).
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREM-STATUS-CODE           PIC X(3).
           05  TREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREM-CANCELLED-FLAG        PIC X.
           05  TREM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREM-FILLER          PIC X(24).
