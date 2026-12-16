      * ==================================================================
      * COPYBOOK : ENDF01WH - AMER FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF01WH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(10).
           05  ENDF-CONTACT-EMAIL         PIC X(80).
           05  ENDF-LINE-COUNT            PIC S9(9) COMP.
           05  ENDF-LIEN-FLAG             PIC X.
           05  ENDF-QUANTITY              PIC S9(9) COMP.
           05  ENDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDF-EXPIRY-DATE           PIC 9(8).
           05  ENDF-EXPIRY-DATE-R REDEFINES ENDF-EXPIRY-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-REMARKS               PIC X(120).
           05  ENDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDF-CANCELLED-FLAG        PIC X.
           05  ENDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDF-FILLER          PIC X(33).
