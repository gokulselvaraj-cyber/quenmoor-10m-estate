      * ==================================================================
      * COPYBOOK : REFF03I7 - GULF FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF03I7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-PORT-OF-DISCHARGE     PIC X(5).
           05  REFF-STATUS-CODE           PIC X(3).
           05  REFF-LIEN-FLAG             PIC X.
           05  REFF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFF-SETTLEMENT-DATE       PIC 9(8).
           05  REFF-SETTLEMENT-DATE-R REDEFINES REFF-SETTLEMENT-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFF-EFFECTIVE-DATE        PIC 9(8).
           05  REFF-EFFECTIVE-DATE-R REDEFINES REFF-EFFECTIVE-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFF-FILLER          PIC X(23).
