      * ==================================================================
      * COPYBOOK : INCI02CD - NORDIC INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI02CD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(16).
           05  INCI-SURVEYOR-REF          PIC X(12).
           05  INCI-CREATED-BY            PIC X(12).
           05  INCI-COUNTRY-CODE          PIC X(2).
           05  INCI-APPROVED-FLAG         PIC X.
           05  INCI-LINE-COUNT            PIC S9(9) COMP.
           05  INCI-PORT-OF-DISCHARGE     PIC X(5).
           05  INCI-LIEN-FLAG             PIC X.
           05  INCI-UPDATED-TS            PIC X(26).
           05  INCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCI-VESSEL-NAME           PIC X(40).
           05  INCI-FILLER          PIC X(29).
