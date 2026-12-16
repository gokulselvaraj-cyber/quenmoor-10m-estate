      * ==================================================================
      * COPYBOOK : ALLP04TA - LEVANT PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP04TA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-CREATED-TS            PIC X(26).
           05  ALLP-COUNTRY-CODE          PIC X(2).
           05  ALLP-CURRENCY-CODE         PIC X(3).
           05  ALLP-LINE-COUNT            PIC S9(9) COMP.
           05  ALLP-CREATED-BY            PIC X(12).
           05  ALLP-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLP-STATUS-CODE           PIC X(3).
           05  ALLP-PORT-OF-LOADING       PIC X(5).
           05  ALLP-FILLER          PIC X(38).
