      * ==================================================================
      * COPYBOOK : CLAL05SD - APAC1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL05SD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-PORT-OF-LOADING       PIC X(5).
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-FILLER          PIC X(29).
