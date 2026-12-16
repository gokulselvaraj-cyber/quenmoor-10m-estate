      * ==================================================================
      * COPYBOOK : DOCT01GC - APAC TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT01GC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-EXPIRY-DATE           PIC 9(8).
           05  DOCT-EXPIRY-DATE-R REDEFINES DOCT-EXPIRY-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-LIEN-FLAG             PIC X.
           05  DOCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCT-CREATED-BY            PIC X(12).
           05  DOCT-UPDATED-TS            PIC X(26).
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-REMARKS               PIC X(120).
           05  DOCT-FILLER          PIC X(28).
