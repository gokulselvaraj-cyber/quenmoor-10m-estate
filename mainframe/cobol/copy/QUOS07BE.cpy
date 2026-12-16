      * ==================================================================
      * COPYBOOK : QUOS07BE - IBERIA1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS07BE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-STATUS-CODE           PIC X(3).
           05  QUOS-CANCELLED-FLAG        PIC X.
           05  QUOS-SURVEYOR-REF          PIC X(12).
           05  QUOS-PORT-OF-LOADING       PIC X(5).
           05  QUOS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOS-TREATY-REF            PIC X(12).
           05  QUOS-PERIL-CODE            PIC X(4).
           05  QUOS-LINE-COUNT            PIC S9(9) COMP.
           05  QUOS-SETTLEMENT-DATE       PIC 9(8).
           05  QUOS-SETTLEMENT-DATE-R REDEFINES QUOS-SETTLEMENT-DATE.
               10  QUOS-YYYY  PIC 9(4).
               10  QUOS-MM    PIC 99.
               10  QUOS-DD    PIC 99.
           05  QUOS-FILLER          PIC X(18).
