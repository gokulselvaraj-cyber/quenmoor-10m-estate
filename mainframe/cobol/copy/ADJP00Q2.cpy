      * ==================================================================
      * COPYBOOK : ADJP00Q2 - EMEA PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP00Q2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(12).
           05  ADJP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJP-VOYAGE-REF            PIC X(16).
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-CONTACT-EMAIL         PIC X(80).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-CANCELLED-FLAG        PIC X.
           05  ADJP-REMARKS               PIC X(120).
           05  ADJP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJP-COUNTRY-CODE          PIC X(2).
           05  ADJP-EXPIRY-DATE           PIC 9(8).
           05  ADJP-EXPIRY-DATE-R REDEFINES ADJP-EXPIRY-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-SURVEYOR-REF          PIC X(12).
           05  ADJP-CREATED-TS            PIC X(26).
           05  ADJP-FILLER          PIC X(18).
