      * ==================================================================
      * COPYBOOK : INCM03EP - GULF MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM03EP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(16).
           05  INCM-LIEN-FLAG             PIC X.
           05  INCM-TREATY-REF            PIC X(12).
           05  INCM-SURVEYOR-REF          PIC X(12).
           05  INCM-COUNTRY-CODE          PIC X(2).
           05  INCM-EFFECTIVE-DATE        PIC 9(8).
           05  INCM-EFFECTIVE-DATE-R REDEFINES INCM-EFFECTIVE-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-PORT-OF-DISCHARGE     PIC X(5).
           05  INCM-CURRENCY-CODE         PIC X(3).
           05  INCM-CREATED-TS            PIC X(26).
           05  INCM-VESSEL-NAME           PIC X(40).
           05  INCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCM-APPROVED-FLAG         PIC X.
           05  INCM-FILLER          PIC X(17).
