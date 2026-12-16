      * ==================================================================
      * COPYBOOK : QUOI05LQ - APAC1INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI05LQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(16).
           05  QUOI-PRIORITY              PIC S9(9) COMP.
           05  QUOI-SURVEYOR-REF          PIC X(12).
           05  QUOI-LIEN-FLAG             PIC X.
           05  QUOI-SETTLEMENT-DATE       PIC 9(8).
           05  QUOI-SETTLEMENT-DATE-R REDEFINES QUOI-SETTLEMENT-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-INSURED-NAME          PIC X(60).
           05  QUOI-COUNTRY-CODE          PIC X(2).
           05  QUOI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-EXPIRY-DATE           PIC 9(8).
           05  QUOI-EXPIRY-DATE-R REDEFINES QUOI-EXPIRY-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-BROKER-REF            PIC X(14).
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-VESSEL-NAME           PIC X(40).
           05  QUOI-FILLER          PIC X(30).
