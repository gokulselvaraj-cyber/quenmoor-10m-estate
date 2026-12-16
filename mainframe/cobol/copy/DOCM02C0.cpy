      * ==================================================================
      * COPYBOOK : DOCM02C0 - NORDIC MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM02C0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(12).
           05  DOCM-CURRENCY-CODE         PIC X(3).
           05  DOCM-UPDATED-TS            PIC X(26).
           05  DOCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCM-PORT-OF-LOADING       PIC X(5).
           05  DOCM-REMARKS               PIC X(120).
           05  DOCM-STATUS-CODE           PIC X(3).
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-INSURED-NAME          PIC X(60).
           05  DOCM-FILLER          PIC X(16).
