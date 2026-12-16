      * ==================================================================
      * COPYBOOK : HOLH004B - HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH004B.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(16).
           05  HOLH-CONTACT-EMAIL         PIC X(80).
           05  HOLH-SETTLEMENT-DATE       PIC 9(8).
           05  HOLH-SETTLEMENT-DATE-R REDEFINES HOLH-SETTLEMENT-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-REMARKS               PIC X(120).
           05  HOLH-SURVEYOR-REF          PIC X(12).
           05  HOLH-PRIORITY              PIC S9(9) COMP.
           05  HOLH-LINE-COUNT            PIC S9(9) COMP.
           05  HOLH-CREATED-BY            PIC X(12).
           05  HOLH-EFFECTIVE-DATE        PIC 9(8).
           05  HOLH-EFFECTIVE-DATE-R REDEFINES HOLH-EFFECTIVE-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-APPROVED-FLAG         PIC X.
           05  HOLH-STATUS-CODE           PIC X(3).
           05  HOLH-PERIL-CODE            PIC X(4).
           05  HOLH-FILLER          PIC X(27).
