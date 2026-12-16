      * ==================================================================
      * COPYBOOK : RETP07OK - IBERIA1PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP07OK.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(12).
           05  RETP-LIEN-FLAG             PIC X.
           05  RETP-REMARKS               PIC X(120).
           05  RETP-CREATED-BY            PIC X(12).
           05  RETP-CONTACT-EMAIL         PIC X(80).
           05  RETP-TREATY-REF            PIC X(12).
           05  RETP-EXPIRY-DATE           PIC 9(8).
           05  RETP-EXPIRY-DATE-R REDEFINES RETP-EXPIRY-DATE.
               10  RETP-YYYY  PIC 9(4).
               10  RETP-MM    PIC 99.
               10  RETP-DD    PIC 99.
           05  RETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETP-CREATED-TS            PIC X(26).
           05  RETP-FILLER          PIC X(36).
