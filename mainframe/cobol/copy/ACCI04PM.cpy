      * ==================================================================
      * COPYBOOK : ACCI04PM - LEVANT INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI04PM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(10).
           05  ACCI-REMARKS               PIC X(120).
           05  ACCI-PORT-OF-LOADING       PIC X(5).
           05  ACCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCI-CONTACT-EMAIL         PIC X(80).
           05  ACCI-INSURED-NAME          PIC X(60).
           05  ACCI-VOYAGE-REF            PIC X(16).
           05  ACCI-PERIL-CODE            PIC X(4).
           05  ACCI-FILLER          PIC X(26).
