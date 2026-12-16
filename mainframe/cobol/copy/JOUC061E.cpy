      * ==================================================================
      * COPYBOOK : JOUC061E - APAC1CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC061E.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(16).
           05  JOUC-CANCELLED-FLAG        PIC X.
           05  JOUC-REMARKS               PIC X(120).
           05  JOUC-BROKER-REF            PIC X(14).
           05  JOUC-SURVEYOR-REF          PIC X(12).
           05  JOUC-CONTACT-EMAIL         PIC X(80).
           05  JOUC-CREATED-BY            PIC X(12).
           05  JOUC-LINE-COUNT            PIC S9(9) COMP.
           05  JOUC-VESSEL-NAME           PIC X(40).
           05  JOUC-COUNTRY-CODE          PIC X(2).
           05  JOUC-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUC-QUANTITY              PIC S9(9) COMP.
           05  JOUC-FILLER          PIC X(18).
