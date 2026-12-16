      * ==================================================================
      * COPYBOOK : VESL01WP - AMER LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL01WP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(12).
           05  VESL-PORT-OF-DISCHARGE     PIC X(5).
           05  VESL-PERIL-CODE            PIC X(4).
           05  VESL-LIEN-FLAG             PIC X.
           05  VESL-BROKER-REF            PIC X(14).
           05  VESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESL-EFFECTIVE-DATE        PIC 9(8).
           05  VESL-EFFECTIVE-DATE-R REDEFINES VESL-EFFECTIVE-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-CREATED-BY            PIC X(12).
           05  VESL-LINE-COUNT            PIC S9(9) COMP.
           05  VESL-CARGO-CLASS           PIC X(4).
           05  VESL-EXPIRY-DATE           PIC 9(8).
           05  VESL-EXPIRY-DATE-R REDEFINES VESL-EXPIRY-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESL-FILLER          PIC X(17).
