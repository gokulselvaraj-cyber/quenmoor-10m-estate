      * ==================================================================
      * COPYBOOK : SURO05W4 - APAC1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO05W4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(12).
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-PORT-OF-LOADING       PIC X(5).
           05  SURO-VESSEL-NAME           PIC X(40).
           05  SURO-EFFECTIVE-DATE        PIC 9(8).
           05  SURO-EFFECTIVE-DATE-R REDEFINES SURO-EFFECTIVE-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-CONTACT-EMAIL         PIC X(80).
           05  SURO-SETTLEMENT-DATE       PIC 9(8).
           05  SURO-SETTLEMENT-DATE-R REDEFINES SURO-SETTLEMENT-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-CREATED-BY            PIC X(12).
           05  SURO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURO-FILLER          PIC X(20).
