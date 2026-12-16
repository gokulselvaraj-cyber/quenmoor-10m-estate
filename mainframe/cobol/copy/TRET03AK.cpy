      * ==================================================================
      * COPYBOOK : TRET03AK - IBERIA TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET03AK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(16).
           05  TRET-PORT-OF-DISCHARGE     PIC X(5).
           05  TRET-CANCELLED-FLAG        PIC X.
           05  TRET-PERIL-CODE            PIC X(4).
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-CREATED-BY            PIC X(12).
           05  TRET-LIEN-FLAG             PIC X.
           05  TRET-CONTACT-EMAIL         PIC X(80).
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRET-APPROVED-FLAG         PIC X.
           05  TRET-SURVEYOR-REF          PIC X(12).
           05  TRET-FILLER          PIC X(36).
