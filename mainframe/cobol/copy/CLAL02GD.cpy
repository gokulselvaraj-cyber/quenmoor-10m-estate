      * ==================================================================
      * COPYBOOK : CLAL02GD - NORDIC LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL02GD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-QUANTITY              PIC S9(9) COMP.
           05  CLAL-VOYAGE-REF            PIC X(16).
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-EFFECTIVE-DATE        PIC 9(8).
           05  CLAL-EFFECTIVE-DATE-R REDEFINES CLAL-EFFECTIVE-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-FILLER          PIC X(29).
