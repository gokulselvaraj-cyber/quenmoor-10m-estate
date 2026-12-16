      * ==================================================================
      * COPYBOOK : ACCB077M - NORDIC1BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB077M.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(12).
           05  ACCB-UPDATED-TS            PIC X(26).
           05  ACCB-INSURED-NAME          PIC X(60).
           05  ACCB-REMARKS               PIC X(120).
           05  ACCB-SURVEYOR-REF          PIC X(12).
           05  ACCB-EXPIRY-DATE           PIC 9(8).
           05  ACCB-EXPIRY-DATE-R REDEFINES ACCB-EXPIRY-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-VESSEL-NAME           PIC X(40).
           05  ACCB-LIEN-FLAG             PIC X.
           05  ACCB-CONTACT-EMAIL         PIC X(80).
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-FILLER          PIC X(26).
