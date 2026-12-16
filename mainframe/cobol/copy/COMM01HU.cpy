      * ==================================================================
      * COPYBOOK : COMM01HU - APAC MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM01HU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(16).
           05  COMM-LINE-COUNT            PIC S9(9) COMP.
           05  COMM-CANCELLED-FLAG        PIC X.
           05  COMM-EXPIRY-DATE           PIC 9(8).
           05  COMM-EXPIRY-DATE-R REDEFINES COMM-EXPIRY-DATE.
               10  COMM-YYYY  PIC 9(4).
               10  COMM-MM    PIC 99.
               10  COMM-DD    PIC 99.
           05  COMM-PORT-OF-DISCHARGE     PIC X(5).
           05  COMM-STATUS-CODE           PIC X(3).
           05  COMM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMM-CARGO-CLASS           PIC X(4).
           05  COMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMM-BROKER-REF            PIC X(14).
           05  COMM-FILLER          PIC X(34).
