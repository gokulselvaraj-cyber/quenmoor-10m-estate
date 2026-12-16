      * ==================================================================
      * COPYBOOK : PREP04GH - LEVANT PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP04GH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(12).
           05  PREP-LINE-COUNT            PIC S9(9) COMP.
           05  PREP-EFFECTIVE-DATE        PIC 9(8).
           05  PREP-EFFECTIVE-DATE-R REDEFINES PREP-EFFECTIVE-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-PORT-OF-LOADING       PIC X(5).
           05  PREP-TREATY-REF            PIC X(12).
           05  PREP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREP-REMARKS               PIC X(120).
           05  PREP-VOYAGE-REF            PIC X(16).
           05  PREP-QUANTITY              PIC S9(9) COMP.
           05  PREP-FILLER          PIC X(33).
