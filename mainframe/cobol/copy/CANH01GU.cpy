      * ==================================================================
      * COPYBOOK : CANH01GU - APAC HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH01GU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(10).
           05  CANH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANH-LINE-COUNT            PIC S9(9) COMP.
           05  CANH-PORT-OF-DISCHARGE     PIC X(5).
           05  CANH-SETTLEMENT-DATE       PIC 9(8).
           05  CANH-SETTLEMENT-DATE-R REDEFINES CANH-SETTLEMENT-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-EFFECTIVE-DATE        PIC 9(8).
           05  CANH-EFFECTIVE-DATE-R REDEFINES CANH-EFFECTIVE-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-COUNTRY-CODE          PIC X(2).
           05  CANH-EXPIRY-DATE           PIC 9(8).
           05  CANH-EXPIRY-DATE-R REDEFINES CANH-EXPIRY-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-FILLER          PIC X(22).
