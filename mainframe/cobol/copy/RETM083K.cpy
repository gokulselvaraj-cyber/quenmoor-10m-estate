      * ==================================================================
      * COPYBOOK : RETM083K - GULF1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM083K.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(16).
           05  RETM-EXPIRY-DATE           PIC 9(8).
           05  RETM-EXPIRY-DATE-R REDEFINES RETM-EXPIRY-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-QUANTITY              PIC S9(9) COMP.
           05  RETM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETM-UPDATED-TS            PIC X(26).
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-TREATY-REF            PIC X(12).
           05  RETM-PERIL-CODE            PIC X(4).
           05  RETM-PRIORITY              PIC S9(9) COMP.
           05  RETM-CURRENCY-CODE         PIC X(3).
           05  RETM-LIEN-FLAG             PIC X.
           05  RETM-CONTACT-EMAIL         PIC X(80).
           05  RETM-FILLER          PIC X(24).
