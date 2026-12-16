      * ==================================================================
      * COPYBOOK : INCM02AP - NORDIC MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM02AP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(12).
           05  INCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCM-EXPIRY-DATE           PIC 9(8).
           05  INCM-EXPIRY-DATE-R REDEFINES INCM-EXPIRY-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-STATUS-CODE           PIC X(3).
           05  INCM-LINE-COUNT            PIC S9(9) COMP.
           05  INCM-CANCELLED-FLAG        PIC X.
           05  INCM-REMARKS               PIC X(120).
           05  INCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCM-VESSEL-NAME           PIC X(40).
           05  INCM-EFFECTIVE-DATE        PIC 9(8).
           05  INCM-EFFECTIVE-DATE-R REDEFINES INCM-EFFECTIVE-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-CARGO-CLASS           PIC X(4).
           05  INCM-FILLER          PIC X(17).
