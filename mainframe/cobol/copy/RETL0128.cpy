      * ==================================================================
      * COPYBOOK : RETL0128 - EMEA LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL0128.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(10).
           05  RETL-PORT-OF-DISCHARGE     PIC X(5).
           05  RETL-REMARKS               PIC X(120).
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-VOYAGE-REF            PIC X(16).
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETL-SURVEYOR-REF          PIC X(12).
           05  RETL-EFFECTIVE-DATE        PIC 9(8).
           05  RETL-EFFECTIVE-DATE-R REDEFINES RETL-EFFECTIVE-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-APPROVED-FLAG         PIC X.
           05  RETL-UPDATED-TS            PIC X(26).
           05  RETL-VESSEL-NAME           PIC X(40).
           05  RETL-FILLER          PIC X(24).
