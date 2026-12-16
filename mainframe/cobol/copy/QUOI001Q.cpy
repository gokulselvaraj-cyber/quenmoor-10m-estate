      * ==================================================================
      * COPYBOOK : QUOI001Q - INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI001Q.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(12).
           05  QUOI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOI-TREATY-REF            PIC X(12).
           05  QUOI-SURVEYOR-REF          PIC X(12).
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-LIEN-FLAG             PIC X.
           05  QUOI-LINE-COUNT            PIC S9(9) COMP.
           05  QUOI-PERIL-CODE            PIC X(4).
           05  QUOI-CREATED-TS            PIC X(26).
           05  QUOI-EFFECTIVE-DATE        PIC 9(8).
           05  QUOI-EFFECTIVE-DATE-R REDEFINES QUOI-EFFECTIVE-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-UPDATED-TS            PIC X(26).
           05  QUOI-FILLER          PIC X(30).
