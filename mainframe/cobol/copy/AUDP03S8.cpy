      * ==================================================================
      * COPYBOOK : AUDP03S8 - GULF PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP03S8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-BROKER-REF            PIC X(14).
           05  AUDP-PERIL-CODE            PIC X(4).
           05  AUDP-LINE-COUNT            PIC S9(9) COMP.
           05  AUDP-TREATY-REF            PIC X(12).
           05  AUDP-COUNTRY-CODE          PIC X(2).
           05  AUDP-PRIORITY              PIC S9(9) COMP.
           05  AUDP-UPDATED-TS            PIC X(26).
           05  AUDP-CURRENCY-CODE         PIC X(3).
           05  AUDP-INSURED-NAME          PIC X(60).
           05  AUDP-CREATED-TS            PIC X(26).
           05  AUDP-FILLER          PIC X(24).
