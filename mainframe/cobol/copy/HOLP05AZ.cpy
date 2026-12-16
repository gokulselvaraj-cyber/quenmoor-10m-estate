      * ==================================================================
      * COPYBOOK : HOLP05AZ - EMEA1PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP05AZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(16).
           05  HOLP-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLP-TREATY-REF            PIC X(12).
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLP-PORT-OF-LOADING       PIC X(5).
           05  HOLP-CARGO-CLASS           PIC X(4).
           05  HOLP-SURVEYOR-REF          PIC X(12).
           05  HOLP-QUANTITY              PIC S9(9) COMP.
           05  HOLP-EFFECTIVE-DATE        PIC 9(8).
           05  HOLP-EFFECTIVE-DATE-R REDEFINES HOLP-EFFECTIVE-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-FILLER          PIC X(27).
