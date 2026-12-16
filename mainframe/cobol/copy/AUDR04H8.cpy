      * ==================================================================
      * COPYBOOK : AUDR04H8 - LEVANT REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR04H8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(12).
           05  AUDR-INSURED-NAME          PIC X(60).
           05  AUDR-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDR-BROKER-REF            PIC X(14).
           05  AUDR-COUNTRY-CODE          PIC X(2).
           05  AUDR-CREATED-BY            PIC X(12).
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-LIEN-FLAG             PIC X.
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-SETTLEMENT-DATE       PIC 9(8).
           05  AUDR-SETTLEMENT-DATE-R REDEFINES AUDR-SETTLEMENT-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-FILLER          PIC X(36).
