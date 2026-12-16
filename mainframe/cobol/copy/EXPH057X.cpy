      * ==================================================================
      * COPYBOOK : EXPH057X - EMEA1HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH057X.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(12).
           05  EXPH-BROKER-REF            PIC X(14).
           05  EXPH-CREATED-BY            PIC X(12).
           05  EXPH-COUNTRY-CODE          PIC X(2).
           05  EXPH-SETTLEMENT-DATE       PIC 9(8).
           05  EXPH-SETTLEMENT-DATE-R REDEFINES EXPH-SETTLEMENT-DATE.
               10  EXPH-YYYY  PIC 9(4).
               10  EXPH-MM    PIC 99.
               10  EXPH-DD    PIC 99.
           05  EXPH-CARGO-CLASS           PIC X(4).
           05  EXPH-PRIORITY              PIC S9(9) COMP.
           05  EXPH-CANCELLED-FLAG        PIC X.
           05  EXPH-VESSEL-NAME           PIC X(40).
           05  EXPH-FILLER          PIC X(37).
