      * ==================================================================
      * COPYBOOK : TREB065W - AMER1BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB065W.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(12).
           05  TREB-CREATED-TS            PIC X(26).
           05  TREB-CONTACT-EMAIL         PIC X(80).
           05  TREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREB-EXPIRY-DATE           PIC 9(8).
           05  TREB-EXPIRY-DATE-R REDEFINES TREB-EXPIRY-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-SURVEYOR-REF          PIC X(12).
           05  TREB-PORT-OF-DISCHARGE     PIC X(5).
           05  TREB-COUNTRY-CODE          PIC X(2).
           05  TREB-APPROVED-FLAG         PIC X.
           05  TREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREB-TREATY-REF            PIC X(12).
           05  TREB-FILLER          PIC X(36).
