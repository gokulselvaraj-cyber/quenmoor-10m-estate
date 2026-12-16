      * ==================================================================
      * COPYBOOK : INCM02UP - IBERIA MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM02UP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(10).
           05  INCM-PERIL-CODE            PIC X(4).
           05  INCM-SURVEYOR-REF          PIC X(12).
           05  INCM-INSURED-NAME          PIC X(60).
           05  INCM-LINE-COUNT            PIC S9(9) COMP.
           05  INCM-CREATED-TS            PIC X(26).
           05  INCM-APPROVED-FLAG         PIC X.
           05  INCM-PORT-OF-LOADING       PIC X(5).
           05  INCM-STATUS-CODE           PIC X(3).
           05  INCM-CONTACT-EMAIL         PIC X(80).
           05  INCM-FILLER          PIC X(17).
