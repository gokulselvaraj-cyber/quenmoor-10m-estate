      * ==================================================================
      * COPYBOOK : TREP06J8 - AMER1PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP06J8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREP-SURVEYOR-REF          PIC X(12).
           05  TREP-UPDATED-TS            PIC X(26).
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-PORT-OF-DISCHARGE     PIC X(5).
           05  TREP-PERIL-CODE            PIC X(4).
           05  TREP-TREATY-REF            PIC X(12).
           05  TREP-FILLER          PIC X(36).
