      * ==================================================================
      * COPYBOOK : JOUC025E - AMER CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC025E.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(16).
           05  JOUC-EFFECTIVE-DATE        PIC 9(8).
           05  JOUC-EFFECTIVE-DATE-R REDEFINES JOUC-EFFECTIVE-DATE.
               10  JOUC-YYYY  PIC 9(4).
               10  JOUC-MM    PIC 99.
               10  JOUC-DD    PIC 99.
           05  JOUC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUC-PORT-OF-LOADING       PIC X(5).
           05  JOUC-VOYAGE-REF            PIC X(16).
           05  JOUC-COUNTRY-CODE          PIC X(2).
           05  JOUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUC-EXPIRY-DATE           PIC 9(8).
           05  JOUC-EXPIRY-DATE-R REDEFINES JOUC-EXPIRY-DATE.
               10  JOUC-YYYY  PIC 9(4).
               10  JOUC-MM    PIC 99.
               10  JOUC-DD    PIC 99.
           05  JOUC-TREATY-REF            PIC X(12).
           05  JOUC-CURRENCY-CODE         PIC X(3).
           05  JOUC-QUANTITY              PIC S9(9) COMP.
           05  JOUC-FILLER          PIC X(18).
