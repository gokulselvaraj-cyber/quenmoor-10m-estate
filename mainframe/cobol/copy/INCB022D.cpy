      * ==================================================================
      * COPYBOOK : INCB022D - AMER BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB022D.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(16).
           05  INCB-EXPIRY-DATE           PIC 9(8).
           05  INCB-EXPIRY-DATE-R REDEFINES INCB-EXPIRY-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-APPROVED-FLAG         PIC X.
           05  INCB-LIEN-FLAG             PIC X.
           05  INCB-LINE-COUNT            PIC S9(9) COMP.
           05  INCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCB-SURVEYOR-REF          PIC X(12).
           05  INCB-FILLER          PIC X(29).
