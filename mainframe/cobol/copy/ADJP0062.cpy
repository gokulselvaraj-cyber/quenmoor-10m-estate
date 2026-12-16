      * ==================================================================
      * COPYBOOK : ADJP0062 - PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP0062.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-PORT-OF-LOADING       PIC X(5).
           05  ADJP-INSURED-NAME          PIC X(60).
           05  ADJP-LIEN-FLAG             PIC X.
           05  ADJP-CONTACT-EMAIL         PIC X(80).
           05  ADJP-QUANTITY              PIC S9(9) COMP.
           05  ADJP-SURVEYOR-REF          PIC X(12).
           05  ADJP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJP-EXPIRY-DATE           PIC 9(8).
           05  ADJP-EXPIRY-DATE-R REDEFINES ADJP-EXPIRY-DATE.
               10  ADJP-YYYY  PIC 9(4).
               10  ADJP-MM    PIC 99.
               10  ADJP-DD    PIC 99.
           05  ADJP-FILLER          PIC X(18).
