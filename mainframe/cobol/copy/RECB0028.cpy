      * ==================================================================
      * COPYBOOK : RECB0028 - BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB0028.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(10).
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-REMARKS               PIC X(120).
           05  RECB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-FILLER          PIC X(24).
