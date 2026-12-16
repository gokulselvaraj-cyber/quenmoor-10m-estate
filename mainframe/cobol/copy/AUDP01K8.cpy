      * ==================================================================
      * COPYBOOK : AUDP01K8 - APAC PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP01K8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(16).
           05  AUDP-VESSEL-NAME           PIC X(40).
           05  AUDP-CREATED-BY            PIC X(12).
           05  AUDP-CANCELLED-FLAG        PIC X.
           05  AUDP-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-EFFECTIVE-DATE        PIC 9(8).
           05  AUDP-EFFECTIVE-DATE-R REDEFINES AUDP-EFFECTIVE-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-APPROVED-FLAG         PIC X.
           05  AUDP-TREATY-REF            PIC X(12).
           05  AUDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-FILLER          PIC X(24).
