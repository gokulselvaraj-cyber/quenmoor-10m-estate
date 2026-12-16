      * ==================================================================
      * COPYBOOK : WARH040N - BALTIC HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH040N.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(10).
           05  WARH-LINE-COUNT            PIC S9(9) COMP.
           05  WARH-SURVEYOR-REF          PIC X(12).
           05  WARH-TREATY-REF            PIC X(12).
           05  WARH-CARGO-CLASS           PIC X(4).
           05  WARH-QUANTITY              PIC S9(9) COMP.
           05  WARH-VOYAGE-REF            PIC X(16).
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-CURRENCY-CODE         PIC X(3).
           05  WARH-STATUS-CODE           PIC X(3).
           05  WARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARH-SETTLEMENT-DATE       PIC 9(8).
           05  WARH-SETTLEMENT-DATE-R REDEFINES WARH-SETTLEMENT-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-COUNTRY-CODE          PIC X(2).
           05  WARH-FILLER          PIC X(39).
