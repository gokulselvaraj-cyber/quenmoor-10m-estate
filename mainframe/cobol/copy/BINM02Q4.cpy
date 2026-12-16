      * ==================================================================
      * COPYBOOK : BINM02Q4 - NORDIC MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM02Q4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(16).
           05  BINM-REMARKS               PIC X(120).
           05  BINM-SURVEYOR-REF          PIC X(12).
           05  BINM-TREATY-REF            PIC X(12).
           05  BINM-CANCELLED-FLAG        PIC X.
           05  BINM-APPROVED-FLAG         PIC X.
           05  BINM-VOYAGE-REF            PIC X(16).
           05  BINM-INSURED-NAME          PIC X(60).
           05  BINM-COUNTRY-CODE          PIC X(2).
           05  BINM-CREATED-TS            PIC X(26).
           05  BINM-FILLER          PIC X(20).
