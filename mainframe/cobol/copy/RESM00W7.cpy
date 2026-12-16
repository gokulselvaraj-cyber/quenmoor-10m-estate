      * ==================================================================
      * COPYBOOK : RESM00W7 - EMEA MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM00W7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CURRENCY-CODE         PIC X(3).
           05  RESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESM-VOYAGE-REF            PIC X(16).
           05  RESM-PERIL-CODE            PIC X(4).
           05  RESM-SURVEYOR-REF          PIC X(12).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-LIEN-FLAG             PIC X.
           05  RESM-FILLER          PIC X(23).
