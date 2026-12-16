      * ==================================================================
      * COPYBOOK : JOUF0222 - AMER FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF0222.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(10).
           05  JOUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUF-PORT-OF-LOADING       PIC X(5).
           05  JOUF-EXPIRY-DATE           PIC 9(8).
           05  JOUF-EXPIRY-DATE-R REDEFINES JOUF-EXPIRY-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-SURVEYOR-REF          PIC X(12).
           05  JOUF-CURRENCY-CODE         PIC X(3).
           05  JOUF-LIEN-FLAG             PIC X.
           05  JOUF-SETTLEMENT-DATE       PIC 9(8).
           05  JOUF-SETTLEMENT-DATE-R REDEFINES JOUF-SETTLEMENT-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-EFFECTIVE-DATE        PIC 9(8).
           05  JOUF-EFFECTIVE-DATE-R REDEFINES JOUF-EFFECTIVE-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-STATUS-CODE           PIC X(3).
           05  JOUF-CARGO-CLASS           PIC X(4).
           05  JOUF-FILLER          PIC X(18).
