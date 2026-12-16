      * ==================================================================
      * COPYBOOK : INST0073 - TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST0073.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-REMARKS               PIC X(120).
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CREATED-BY            PIC X(12).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-FILLER          PIC X(31).
