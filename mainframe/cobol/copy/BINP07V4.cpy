      * ==================================================================
      * COPYBOOK : BINP07V4 - GULF1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP07V4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(12).
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-PERIL-CODE            PIC X(4).
           05  BINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINP-LIEN-FLAG             PIC X.
           05  BINP-INSURED-NAME          PIC X(60).
           05  BINP-COUNTRY-CODE          PIC X(2).
           05  BINP-CONTACT-EMAIL         PIC X(80).
           05  BINP-LINE-COUNT            PIC S9(9) COMP.
           05  BINP-UPDATED-TS            PIC X(26).
           05  BINP-FILLER          PIC X(32).
