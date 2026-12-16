      * ==================================================================
      * COPYBOOK : AUDR0158 - APAC REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR0158.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-EXPIRY-DATE           PIC 9(8).
           05  AUDR-EXPIRY-DATE-R REDEFINES AUDR-EXPIRY-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-VESSEL-NAME           PIC X(40).
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDR-APPROVED-FLAG         PIC X.
           05  AUDR-SURVEYOR-REF          PIC X(12).
           05  AUDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDR-LIEN-FLAG             PIC X.
           05  AUDR-CARGO-CLASS           PIC X(4).
           05  AUDR-FILLER          PIC X(36).
