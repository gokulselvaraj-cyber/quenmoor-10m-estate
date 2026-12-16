      * ==================================================================
      * COPYBOOK : RATB0594 - EMEA1BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB0594.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(10).
           05  RATB-EFFECTIVE-DATE        PIC 9(8).
           05  RATB-EFFECTIVE-DATE-R REDEFINES RATB-EFFECTIVE-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATB-SURVEYOR-REF          PIC X(12).
           05  RATB-CONTACT-EMAIL         PIC X(80).
           05  RATB-PORT-OF-LOADING       PIC X(5).
           05  RATB-STATUS-CODE           PIC X(3).
           05  RATB-INSURED-NAME          PIC X(60).
           05  RATB-CANCELLED-FLAG        PIC X.
           05  RATB-FILLER          PIC X(32).
