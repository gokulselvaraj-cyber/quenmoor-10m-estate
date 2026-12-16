      * ==================================================================
      * COPYBOOK : RECB03E8 - GULF BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB03E8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-INSURED-NAME          PIC X(60).
           05  RECB-CANCELLED-FLAG        PIC X.
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-FILLER          PIC X(24).
