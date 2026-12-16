      * ==================================================================
      * COPYBOOK : ADJM0512 - EMEA1MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM0512.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(10).
           05  ADJM-REMARKS               PIC X(120).
           05  ADJM-COUNTRY-CODE          PIC X(2).
           05  ADJM-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJM-CURRENCY-CODE         PIC X(3).
           05  ADJM-PERIL-CODE            PIC X(4).
           05  ADJM-CANCELLED-FLAG        PIC X.
           05  ADJM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJM-APPROVED-FLAG         PIC X.
           05  ADJM-FILLER          PIC X(30).
