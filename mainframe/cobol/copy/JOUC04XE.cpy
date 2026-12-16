      * ==================================================================
      * COPYBOOK : JOUC04XE - LEVANT CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC04XE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(10).
           05  JOUC-PORT-OF-LOADING       PIC X(5).
           05  JOUC-CONTACT-EMAIL         PIC X(80).
           05  JOUC-REMARKS               PIC X(120).
           05  JOUC-CANCELLED-FLAG        PIC X.
           05  JOUC-UPDATED-TS            PIC X(26).
           05  JOUC-INSURED-NAME          PIC X(60).
           05  JOUC-PRIORITY              PIC S9(9) COMP.
           05  JOUC-FILLER          PIC X(18).
