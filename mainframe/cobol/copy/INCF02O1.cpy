      * ==================================================================
      * COPYBOOK : INCF02O1 - NORDIC FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF02O1.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(12).
           05  INCF-CANCELLED-FLAG        PIC X.
           05  INCF-REMARKS               PIC X(120).
           05  INCF-EFFECTIVE-DATE        PIC 9(8).
           05  INCF-EFFECTIVE-DATE-R REDEFINES INCF-EFFECTIVE-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-VESSEL-NAME           PIC X(40).
           05  INCF-CARGO-CLASS           PIC X(4).
           05  INCF-INSURED-NAME          PIC X(60).
           05  INCF-APPROVED-FLAG         PIC X.
           05  INCF-CREATED-TS            PIC X(26).
           05  INCF-FILLER          PIC X(17).
