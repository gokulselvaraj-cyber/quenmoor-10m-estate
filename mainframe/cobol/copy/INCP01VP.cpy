      * ==================================================================
      * COPYBOOK : INCP01VP - AMER PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP01VP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-PERIL-CODE            PIC X(4).
           05  INCP-SURVEYOR-REF          PIC X(12).
           05  INCP-CURRENCY-CODE         PIC X(3).
           05  INCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-QUANTITY              PIC S9(9) COMP.
           05  INCP-EXPIRY-DATE           PIC 9(8).
           05  INCP-EXPIRY-DATE-R REDEFINES INCP-EXPIRY-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-COUNTRY-CODE          PIC X(2).
           05  INCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-LIEN-FLAG             PIC X.
           05  INCP-CANCELLED-FLAG        PIC X.
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-FILLER          PIC X(29).
