      * ==================================================================
      * COPYBOOK : MANF02QN - NORDIC FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF02QN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(16).
           05  MANF-SETTLEMENT-DATE       PIC 9(8).
           05  MANF-SETTLEMENT-DATE-R REDEFINES MANF-SETTLEMENT-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANF-CREATED-BY            PIC X(12).
           05  MANF-CREATED-TS            PIC X(26).
           05  MANF-COUNTRY-CODE          PIC X(2).
           05  MANF-PORT-OF-DISCHARGE     PIC X(5).
           05  MANF-APPROVED-FLAG         PIC X.
           05  MANF-CONTACT-EMAIL         PIC X(80).
           05  MANF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANF-VOYAGE-REF            PIC X(16).
           05  MANF-STATUS-CODE           PIC X(3).
           05  MANF-FILLER          PIC X(39).
