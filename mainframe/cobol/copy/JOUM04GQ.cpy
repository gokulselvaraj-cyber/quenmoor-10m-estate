      * ==================================================================
      * COPYBOOK : JOUM04GQ - LEVANT MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM04GQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(12).
           05  JOUM-VESSEL-NAME           PIC X(40).
           05  JOUM-CREATED-TS            PIC X(26).
           05  JOUM-CONTACT-EMAIL         PIC X(80).
           05  JOUM-VOYAGE-REF            PIC X(16).
           05  JOUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUM-EFFECTIVE-DATE        PIC 9(8).
           05  JOUM-EFFECTIVE-DATE-R REDEFINES JOUM-EFFECTIVE-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-SURVEYOR-REF          PIC X(12).
           05  JOUM-CANCELLED-FLAG        PIC X.
           05  JOUM-COUNTRY-CODE          PIC X(2).
           05  JOUM-CREATED-BY            PIC X(12).
           05  JOUM-FILLER          PIC X(18).
