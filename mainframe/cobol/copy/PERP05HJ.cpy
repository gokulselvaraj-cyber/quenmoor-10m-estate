      * ==================================================================
      * COPYBOOK : PERP05HJ - EMEA1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP05HJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(12).
           05  PERP-PORT-OF-DISCHARGE     PIC X(5).
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-CANCELLED-FLAG        PIC X.
           05  PERP-LINE-COUNT            PIC S9(9) COMP.
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-TREATY-REF            PIC X(12).
           05  PERP-APPROVED-FLAG         PIC X.
           05  PERP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERP-FILLER          PIC X(23).
