      * ==================================================================
      * COPYBOOK : QUOF05DE - EMEA1FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF05DE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-COUNTRY-CODE          PIC X(2).
           05  QUOF-VOYAGE-REF            PIC X(16).
           05  QUOF-EFFECTIVE-DATE        PIC 9(8).
           05  QUOF-EFFECTIVE-DATE-R REDEFINES QUOF-EFFECTIVE-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-CANCELLED-FLAG        PIC X.
           05  QUOF-CARGO-CLASS           PIC X(4).
           05  QUOF-CURRENCY-CODE         PIC X(3).
           05  QUOF-PORT-OF-LOADING       PIC X(5).
           05  QUOF-CREATED-BY            PIC X(12).
           05  QUOF-VESSEL-NAME           PIC X(40).
           05  QUOF-FILLER          PIC X(18).
