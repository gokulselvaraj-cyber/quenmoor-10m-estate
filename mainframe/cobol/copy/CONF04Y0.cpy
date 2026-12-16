      * ==================================================================
      * COPYBOOK : CONF04Y0 - LEVANT FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF04Y0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-PERIL-CODE            PIC X(4).
           05  CONF-SETTLEMENT-DATE       PIC 9(8).
           05  CONF-SETTLEMENT-DATE-R REDEFINES CONF-SETTLEMENT-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-QUANTITY              PIC S9(9) COMP.
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-REMARKS               PIC X(120).
           05  CONF-EFFECTIVE-DATE        PIC 9(8).
           05  CONF-EFFECTIVE-DATE-R REDEFINES CONF-EFFECTIVE-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-FILLER          PIC X(16).
