      * ==================================================================
      * COPYBOOK : AUDP05G8 - EMEA1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP05G8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(16).
           05  AUDP-UPDATED-TS            PIC X(26).
           05  AUDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDP-CANCELLED-FLAG        PIC X.
           05  AUDP-COUNTRY-CODE          PIC X(2).
           05  AUDP-LIEN-FLAG             PIC X.
           05  AUDP-CREATED-BY            PIC X(12).
           05  AUDP-REMARKS               PIC X(120).
           05  AUDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDP-FILLER          PIC X(24).
