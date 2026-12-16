      * ==================================================================
      * COPYBOOK : AUDS01IK - APAC STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS01IK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-CANCELLED-FLAG        PIC X.
           05  AUDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDS-TREATY-REF            PIC X(12).
           05  AUDS-PERIL-CODE            PIC X(4).
           05  AUDS-EXPIRY-DATE           PIC 9(8).
           05  AUDS-EXPIRY-DATE-R REDEFINES AUDS-EXPIRY-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDS-LIEN-FLAG             PIC X.
           05  AUDS-SURVEYOR-REF          PIC X(12).
           05  AUDS-PRIORITY              PIC S9(9) COMP.
           05  AUDS-BROKER-REF            PIC X(14).
           05  AUDS-FILLER          PIC X(36).
