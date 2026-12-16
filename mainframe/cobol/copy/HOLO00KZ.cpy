      * ==================================================================
      * COPYBOOK : HOLO00KZ - EMEA OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO00KZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(16).
           05  HOLO-PERIL-CODE            PIC X(4).
           05  HOLO-INSURED-NAME          PIC X(60).
           05  HOLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLO-STATUS-CODE           PIC X(3).
           05  HOLO-BROKER-REF            PIC X(14).
           05  HOLO-EFFECTIVE-DATE        PIC 9(8).
           05  HOLO-EFFECTIVE-DATE-R REDEFINES HOLO-EFFECTIVE-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-CONTACT-EMAIL         PIC X(80).
           05  HOLO-PORT-OF-LOADING       PIC X(5).
           05  HOLO-FILLER          PIC X(27).
