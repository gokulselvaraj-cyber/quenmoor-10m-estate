      * ==================================================================
      * COPYBOOK : PORO05ZE - APAC1OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO05ZE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(16).
           05  PORO-APPROVED-FLAG         PIC X.
           05  PORO-VESSEL-NAME           PIC X(40).
           05  PORO-PORT-OF-LOADING       PIC X(5).
           05  PORO-CARGO-CLASS           PIC X(4).
           05  PORO-LIEN-FLAG             PIC X.
           05  PORO-PERIL-CODE            PIC X(4).
           05  PORO-VOYAGE-REF            PIC X(16).
           05  PORO-FILLER          PIC X(18).
