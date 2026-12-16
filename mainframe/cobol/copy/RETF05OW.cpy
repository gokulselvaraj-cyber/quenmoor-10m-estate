      * ==================================================================
      * COPYBOOK : RETF05OW - APAC1FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF05OW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-EXPIRY-DATE           PIC 9(8).
           05  RETF-EXPIRY-DATE-R REDEFINES RETF-EXPIRY-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-PERIL-CODE            PIC X(4).
           05  RETF-COUNTRY-CODE          PIC X(2).
           05  RETF-VOYAGE-REF            PIC X(16).
           05  RETF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETF-PRIORITY              PIC S9(9) COMP.
           05  RETF-CONTACT-EMAIL         PIC X(80).
           05  RETF-LIEN-FLAG             PIC X.
           05  RETF-FILLER          PIC X(24).
