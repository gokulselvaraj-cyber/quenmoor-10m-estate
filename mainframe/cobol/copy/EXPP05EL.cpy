      * ==================================================================
      * COPYBOOK : EXPP05EL - EMEA1PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP05EL.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(16).
           05  EXPP-LIEN-FLAG             PIC X.
           05  EXPP-COUNTRY-CODE          PIC X(2).
           05  EXPP-CREATED-BY            PIC X(12).
           05  EXPP-STATUS-CODE           PIC X(3).
           05  EXPP-CREATED-TS            PIC X(26).
           05  EXPP-VESSEL-NAME           PIC X(40).
           05  EXPP-PERIL-CODE            PIC X(4).
           05  EXPP-CURRENCY-CODE         PIC X(3).
           05  EXPP-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPP-VOYAGE-REF            PIC X(16).
           05  EXPP-SURVEYOR-REF          PIC X(12).
           05  EXPP-BROKER-REF            PIC X(14).
           05  EXPP-FILLER          PIC X(37).
