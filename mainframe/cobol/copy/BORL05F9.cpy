      * ==================================================================
      * COPYBOOK : BORL05F9 - EMEA1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL05F9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(16).
           05  BORL-SURVEYOR-REF          PIC X(12).
           05  BORL-APPROVED-FLAG         PIC X.
           05  BORL-CARGO-CLASS           PIC X(4).
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-CREATED-TS            PIC X(26).
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-EFFECTIVE-DATE        PIC 9(8).
           05  BORL-EFFECTIVE-DATE-R REDEFINES BORL-EFFECTIVE-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-FILLER          PIC X(37).
