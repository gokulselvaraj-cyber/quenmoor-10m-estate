      * ==================================================================
      * COPYBOOK : RENH00YH - EMEA HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH00YH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(16).
           05  RENH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENH-EFFECTIVE-DATE        PIC 9(8).
           05  RENH-EFFECTIVE-DATE-R REDEFINES RENH-EFFECTIVE-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-PORT-OF-DISCHARGE     PIC X(5).
           05  RENH-CANCELLED-FLAG        PIC X.
           05  RENH-EXPIRY-DATE           PIC 9(8).
           05  RENH-EXPIRY-DATE-R REDEFINES RENH-EXPIRY-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENH-VOYAGE-REF            PIC X(16).
           05  RENH-CARGO-CLASS           PIC X(4).
           05  RENH-STATUS-CODE           PIC X(3).
           05  RENH-PORT-OF-LOADING       PIC X(5).
           05  RENH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENH-FILLER          PIC X(33).
