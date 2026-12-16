      * ==================================================================
      * COPYBOOK : QUOI00LQ - EMEA INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI00LQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(10).
           05  QUOI-COUNTRY-CODE          PIC X(2).
           05  QUOI-LINE-COUNT            PIC S9(9) COMP.
           05  QUOI-UPDATED-TS            PIC X(26).
           05  QUOI-EFFECTIVE-DATE        PIC 9(8).
           05  QUOI-EFFECTIVE-DATE-R REDEFINES QUOI-EFFECTIVE-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-PERIL-CODE            PIC X(4).
           05  QUOI-PRIORITY              PIC S9(9) COMP.
           05  QUOI-SURVEYOR-REF          PIC X(12).
           05  QUOI-VOYAGE-REF            PIC X(16).
           05  QUOI-CREATED-TS            PIC X(26).
           05  QUOI-FILLER          PIC X(30).
