      * ==================================================================
      * COPYBOOK : CESP05I7 - EMEA1PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP05I7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESP-COUNTRY-CODE          PIC X(2).
           05  CESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESP-PORT-OF-DISCHARGE     PIC X(5).
           05  CESP-CANCELLED-FLAG        PIC X.
           05  CESP-CONTACT-EMAIL         PIC X(80).
           05  CESP-APPROVED-FLAG         PIC X.
           05  CESP-STATUS-CODE           PIC X(3).
           05  CESP-LIEN-FLAG             PIC X.
           05  CESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-VOYAGE-REF            PIC X(16).
           05  CESP-FILLER          PIC X(23).
