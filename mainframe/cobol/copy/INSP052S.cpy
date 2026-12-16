      * ==================================================================
      * COPYBOOK : INSP052S - EMEA1PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP052S.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(20).
