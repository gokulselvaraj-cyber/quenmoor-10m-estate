      * ==================================================================
      * COPYBOOK : AUDL075W - NORDIC1LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL075W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-VOYAGE-REF            PIC X(16).
           05  AUDL-REMARKS               PIC X(120).
           05  AUDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDL-SURVEYOR-REF          PIC X(12).
           05  AUDL-BROKER-REF            PIC X(14).
           05  AUDL-EXPIRY-DATE           PIC 9(8).
           05  AUDL-EXPIRY-DATE-R REDEFINES AUDL-EXPIRY-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-STATUS-CODE           PIC X(3).
           05  AUDL-UPDATED-TS            PIC X(26).
           05  AUDL-INSURED-NAME          PIC X(60).
           05  AUDL-FILLER          PIC X(36).
