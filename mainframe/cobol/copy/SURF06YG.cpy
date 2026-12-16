      * ==================================================================
      * COPYBOOK : SURF06YG - NORDIC1FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF06YG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-VESSEL-NAME           PIC X(40).
           05  SURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURF-TREATY-REF            PIC X(12).
           05  SURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURF-CANCELLED-FLAG        PIC X.
           05  SURF-COUNTRY-CODE          PIC X(2).
           05  SURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURF-SETTLEMENT-DATE       PIC 9(8).
           05  SURF-SETTLEMENT-DATE-R REDEFINES SURF-SETTLEMENT-DATE.
               10  SURF-YYYY  PIC 9(4).
               10  SURF-MM    PIC 99.
               10  SURF-DD    PIC 99.
           05  SURF-FILLER          PIC X(32).
