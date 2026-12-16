      * ==================================================================
      * COPYBOOK : COMM02LU - NORDIC MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM02LU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(16).
           05  COMM-LINE-COUNT            PIC S9(9) COMP.
           05  COMM-CREATED-BY            PIC X(12).
           05  COMM-CURRENCY-CODE         PIC X(3).
           05  COMM-SURVEYOR-REF          PIC X(12).
           05  COMM-CONTACT-EMAIL         PIC X(80).
           05  COMM-LIEN-FLAG             PIC X.
           05  COMM-CREATED-TS            PIC X(26).
           05  COMM-PERIL-CODE            PIC X(4).
           05  COMM-COUNTRY-CODE          PIC X(2).
           05  COMM-FILLER          PIC X(34).
