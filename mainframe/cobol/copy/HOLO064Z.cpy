      * ==================================================================
      * COPYBOOK : HOLO064Z - AMER1OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO064Z.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(12).
           05  HOLO-EFFECTIVE-DATE        PIC 9(8).
           05  HOLO-EFFECTIVE-DATE-R REDEFINES HOLO-EFFECTIVE-DATE.
               10  HOLO-YYYY  PIC 9(4).
               10  HOLO-MM    PIC 99.
               10  HOLO-DD    PIC 99.
           05  HOLO-CONTACT-EMAIL         PIC X(80).
           05  HOLO-PORT-OF-LOADING       PIC X(5).
           05  HOLO-BROKER-REF            PIC X(14).
           05  HOLO-VESSEL-NAME           PIC X(40).
           05  HOLO-TREATY-REF            PIC X(12).
           05  HOLO-UPDATED-TS            PIC X(26).
           05  HOLO-CREATED-BY            PIC X(12).
           05  HOLO-FILLER          PIC X(27).
