      * ==================================================================
      * COPYBOOK : CESP0627 - APAC1PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP0627.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-PRIORITY              PIC S9(9) COMP.
           05  CESP-QUANTITY              PIC S9(9) COMP.
           05  CESP-CREATED-BY            PIC X(12).
           05  CESP-CONTACT-EMAIL         PIC X(80).
           05  CESP-PORT-OF-LOADING       PIC X(5).
           05  CESP-INSURED-NAME          PIC X(60).
           05  CESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-LINE-COUNT            PIC S9(9) COMP.
           05  CESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-LIEN-FLAG             PIC X.
           05  CESP-FILLER          PIC X(23).
