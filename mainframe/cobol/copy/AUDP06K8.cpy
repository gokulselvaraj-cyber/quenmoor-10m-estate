      * ==================================================================
      * COPYBOOK : AUDP06K8 - AMER1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP06K8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(16).
           05  AUDP-PERIL-CODE            PIC X(4).
           05  AUDP-COUNTRY-CODE          PIC X(2).
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-TREATY-REF            PIC X(12).
           05  AUDP-SURVEYOR-REF          PIC X(12).
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDP-BROKER-REF            PIC X(14).
           05  AUDP-PORT-OF-LOADING       PIC X(5).
           05  AUDP-CURRENCY-CODE         PIC X(3).
           05  AUDP-FILLER          PIC X(24).
