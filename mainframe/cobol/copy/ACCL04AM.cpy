      * ==================================================================
      * COPYBOOK : ACCL04AM - BALTIC LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL04AM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(16).
           05  ACCL-LINE-COUNT            PIC S9(9) COMP.
           05  ACCL-SURVEYOR-REF          PIC X(12).
           05  ACCL-SETTLEMENT-DATE       PIC 9(8).
           05  ACCL-SETTLEMENT-DATE-R REDEFINES ACCL-SETTLEMENT-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-REMARKS               PIC X(120).
           05  ACCL-EFFECTIVE-DATE        PIC 9(8).
           05  ACCL-EFFECTIVE-DATE-R REDEFINES ACCL-EFFECTIVE-DATE.
               10  ACCL-YYYY  PIC 9(4).
               10  ACCL-MM    PIC 99.
               10  ACCL-DD    PIC 99.
           05  ACCL-CONTACT-EMAIL         PIC X(80).
           05  ACCL-CANCELLED-FLAG        PIC X.
           05  ACCL-PORT-OF-LOADING       PIC X(5).
           05  ACCL-PRIORITY              PIC S9(9) COMP.
           05  ACCL-FILLER          PIC X(38).
