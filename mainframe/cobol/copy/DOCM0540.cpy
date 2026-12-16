      * ==================================================================
      * COPYBOOK : DOCM0540 - EMEA1MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM0540.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(12).
           05  DOCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCM-EFFECTIVE-DATE        PIC 9(8).
           05  DOCM-EFFECTIVE-DATE-R REDEFINES DOCM-EFFECTIVE-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-EXPIRY-DATE           PIC 9(8).
           05  DOCM-EXPIRY-DATE-R REDEFINES DOCM-EXPIRY-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-LINE-COUNT            PIC S9(9) COMP.
           05  DOCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCM-PRIORITY              PIC S9(9) COMP.
           05  DOCM-FILLER          PIC X(16).
