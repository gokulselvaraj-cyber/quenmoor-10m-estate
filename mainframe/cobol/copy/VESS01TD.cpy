      * ==================================================================
      * COPYBOOK : VESS01TD - AMER STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS01TD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(10).
           05  VESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESS-CARGO-CLASS           PIC X(4).
           05  VESS-SURVEYOR-REF          PIC X(12).
           05  VESS-COUNTRY-CODE          PIC X(2).
           05  VESS-REMARKS               PIC X(120).
           05  VESS-LIEN-FLAG             PIC X.
           05  VESS-PORT-OF-DISCHARGE     PIC X(5).
           05  VESS-CONTACT-EMAIL         PIC X(80).
           05  VESS-APPROVED-FLAG         PIC X.
           05  VESS-FILLER          PIC X(17).
