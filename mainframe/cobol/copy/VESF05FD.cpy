      * ==================================================================
      * COPYBOOK : VESF05FD - EMEA1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF05FD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(16).
           05  VESF-CURRENCY-CODE         PIC X(3).
           05  VESF-CONTACT-EMAIL         PIC X(80).
           05  VESF-PORT-OF-DISCHARGE     PIC X(5).
           05  VESF-INSURED-NAME          PIC X(60).
           05  VESF-UPDATED-TS            PIC X(26).
           05  VESF-EFFECTIVE-DATE        PIC 9(8).
           05  VESF-EFFECTIVE-DATE-R REDEFINES VESF-EFFECTIVE-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-CANCELLED-FLAG        PIC X.
           05  VESF-FILLER          PIC X(17).
