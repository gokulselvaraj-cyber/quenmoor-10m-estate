      * ==================================================================
      * COPYBOOK : INCS06A1 - AMER1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS06A1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(16).
           05  INCS-STATUS-CODE           PIC X(3).
           05  INCS-REMARKS               PIC X(120).
           05  INCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCS-CURRENCY-CODE         PIC X(3).
           05  INCS-CONTACT-EMAIL         PIC X(80).
           05  INCS-LINE-COUNT            PIC S9(9) COMP.
           05  INCS-LIEN-FLAG             PIC X.
           05  INCS-TREATY-REF            PIC X(12).
           05  INCS-PERIL-CODE            PIC X(4).
           05  INCS-VOYAGE-REF            PIC X(16).
           05  INCS-BROKER-REF            PIC X(14).
           05  INCS-FILLER          PIC X(17).
