      * ==================================================================
      * COPYBOOK : SALI01EL - APAC INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI01EL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(16).
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-STATUS-CODE           PIC X(3).
           05  SALI-PORT-OF-DISCHARGE     PIC X(5).
           05  SALI-REMARKS               PIC X(120).
           05  SALI-QUANTITY              PIC S9(9) COMP.
           05  SALI-CANCELLED-FLAG        PIC X.
           05  SALI-COUNTRY-CODE          PIC X(2).
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-FILLER          PIC X(37).
