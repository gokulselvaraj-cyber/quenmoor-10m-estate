      * ==================================================================
      * COPYBOOK : RECI00W8 - EMEA INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI00W8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-APPROVED-FLAG         PIC X.
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECI-PORT-OF-LOADING       PIC X(5).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-UPDATED-TS            PIC X(26).
           05  RECI-EFFECTIVE-DATE        PIC 9(8).
           05  RECI-EFFECTIVE-DATE-R REDEFINES RECI-EFFECTIVE-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-FILLER          PIC X(24).
