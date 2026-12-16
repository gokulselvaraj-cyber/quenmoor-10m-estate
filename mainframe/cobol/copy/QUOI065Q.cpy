      * ==================================================================
      * COPYBOOK : QUOI065Q - AMER1INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI065Q.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(16).
           05  QUOI-CREATED-TS            PIC X(26).
           05  QUOI-PORT-OF-LOADING       PIC X(5).
           05  QUOI-CONTACT-EMAIL         PIC X(80).
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-EFFECTIVE-DATE        PIC 9(8).
           05  QUOI-EFFECTIVE-DATE-R REDEFINES QUOI-EFFECTIVE-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-INSURED-NAME          PIC X(60).
           05  QUOI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOI-FILLER          PIC X(30).
