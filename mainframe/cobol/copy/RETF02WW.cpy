      * ==================================================================
      * COPYBOOK : RETF02WW - IBERIA FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF02WW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(16).
           05  RETF-EXPIRY-DATE           PIC 9(8).
           05  RETF-EXPIRY-DATE-R REDEFINES RETF-EXPIRY-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETF-BROKER-REF            PIC X(14).
           05  RETF-SETTLEMENT-DATE       PIC 9(8).
           05  RETF-SETTLEMENT-DATE-R REDEFINES RETF-SETTLEMENT-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-VOYAGE-REF            PIC X(16).
           05  RETF-CONTACT-EMAIL         PIC X(80).
           05  RETF-CURRENCY-CODE         PIC X(3).
           05  RETF-FILLER          PIC X(24).
