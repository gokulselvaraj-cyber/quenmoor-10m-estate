      * ==================================================================
      * COPYBOOK : MANP03MB - GULF PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP03MB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(16).
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-APPROVED-FLAG         PIC X.
           05  MANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANP-INSURED-NAME          PIC X(60).
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-CONTACT-EMAIL         PIC X(80).
           05  MANP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-SETTLEMENT-DATE       PIC 9(8).
           05  MANP-SETTLEMENT-DATE-R REDEFINES MANP-SETTLEMENT-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-CURRENCY-CODE         PIC X(3).
           05  MANP-UPDATED-TS            PIC X(26).
           05  MANP-PORT-OF-DISCHARGE     PIC X(5).
           05  MANP-FILLER          PIC X(27).
