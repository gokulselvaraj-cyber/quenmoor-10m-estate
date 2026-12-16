      * ==================================================================
      * COPYBOOK : LEDO03TD - GULF OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO03TD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(12).
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-EXPIRY-DATE           PIC 9(8).
           05  LEDO-EXPIRY-DATE-R REDEFINES LEDO-EXPIRY-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-REMARKS               PIC X(120).
           05  LEDO-LIEN-FLAG             PIC X.
           05  LEDO-PERIL-CODE            PIC X(4).
           05  LEDO-SETTLEMENT-DATE       PIC 9(8).
           05  LEDO-SETTLEMENT-DATE-R REDEFINES LEDO-SETTLEMENT-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-VOYAGE-REF            PIC X(16).
           05  LEDO-CONTACT-EMAIL         PIC X(80).
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-SURVEYOR-REF          PIC X(12).
           05  LEDO-FILLER          PIC X(17).
