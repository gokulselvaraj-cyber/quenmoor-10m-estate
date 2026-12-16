      * ==================================================================
      * COPYBOOK : ENDR04L5 - LEVANT REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR04L5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(10).
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-PORT-OF-LOADING       PIC X(5).
           05  ENDR-CONTACT-EMAIL         PIC X(80).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-CREATED-TS            PIC X(26).
           05  ENDR-CURRENCY-CODE         PIC X(3).
           05  ENDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDR-TREATY-REF            PIC X(12).
           05  ENDR-VESSEL-NAME           PIC X(40).
           05  ENDR-CREATED-BY            PIC X(12).
           05  ENDR-PRIORITY              PIC S9(9) COMP.
           05  ENDR-FILLER          PIC X(33).
