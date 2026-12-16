      * ==================================================================
      * COPYBOOK : TARI01LH - APAC INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI01LH.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(10).
           05  TARI-PRIORITY              PIC S9(9) COMP.
           05  TARI-EFFECTIVE-DATE        PIC 9(8).
           05  TARI-EFFECTIVE-DATE-R REDEFINES TARI-EFFECTIVE-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-CREATED-TS            PIC X(26).
           05  TARI-CARGO-CLASS           PIC X(4).
           05  TARI-STATUS-CODE           PIC X(3).
           05  TARI-CANCELLED-FLAG        PIC X.
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-TREATY-REF            PIC X(12).
           05  TARI-PORT-OF-LOADING       PIC X(5).
           05  TARI-LIEN-FLAG             PIC X.
           05  TARI-VESSEL-NAME           PIC X(40).
           05  TARI-SURVEYOR-REF          PIC X(12).
           05  TARI-FILLER          PIC X(21).
