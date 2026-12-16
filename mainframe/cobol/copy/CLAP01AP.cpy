      * ==================================================================
      * COPYBOOK : CLAP01AP - APAC PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP01AP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-VOYAGE-REF            PIC X(16).
           05  CLAP-LINE-COUNT            PIC S9(9) COMP.
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-EXPIRY-DATE           PIC 9(8).
           05  CLAP-EXPIRY-DATE-R REDEFINES CLAP-EXPIRY-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-SETTLEMENT-DATE       PIC 9(8).
           05  CLAP-SETTLEMENT-DATE-R REDEFINES CLAP-SETTLEMENT-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-FILLER          PIC X(17).
