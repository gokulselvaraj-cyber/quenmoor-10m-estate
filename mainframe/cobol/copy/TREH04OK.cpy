      * ==================================================================
      * COPYBOOK : TREH04OK - LEVANT HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH04OK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(12).
           05  TREH-PORT-OF-LOADING       PIC X(5).
           05  TREH-TREATY-REF            PIC X(12).
           05  TREH-QUANTITY              PIC S9(9) COMP.
           05  TREH-UPDATED-TS            PIC X(26).
           05  TREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREH-PRIORITY              PIC S9(9) COMP.
           05  TREH-COUNTRY-CODE          PIC X(2).
           05  TREH-PERIL-CODE            PIC X(4).
           05  TREH-FILLER          PIC X(36).
