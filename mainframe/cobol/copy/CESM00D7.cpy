      * ==================================================================
      * COPYBOOK : CESM00D7 - MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM00D7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(10).
           05  CESM-LINE-COUNT            PIC S9(9) COMP.
           05  CESM-CREATED-BY            PIC X(12).
           05  CESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESM-CONTACT-EMAIL         PIC X(80).
           05  CESM-PORT-OF-DISCHARGE     PIC X(5).
           05  CESM-REMARKS               PIC X(120).
           05  CESM-PERIL-CODE            PIC X(4).
           05  CESM-FILLER          PIC X(35).
