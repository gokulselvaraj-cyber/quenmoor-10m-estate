      * ==================================================================
      * COPYBOOK : RETF00OW - EMEA FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF00OW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(10).
           05  RETF-APPROVED-FLAG         PIC X.
           05  RETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETF-PORT-OF-LOADING       PIC X(5).
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-CONTACT-EMAIL         PIC X(80).
           05  RETF-BROKER-REF            PIC X(14).
           05  RETF-EFFECTIVE-DATE        PIC 9(8).
           05  RETF-EFFECTIVE-DATE-R REDEFINES RETF-EFFECTIVE-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-CARGO-CLASS           PIC X(4).
           05  RETF-FILLER          PIC X(24).
