      * ==================================================================
      * COPYBOOK : CEST02TJ - IBERIA TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST02TJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(12).
           05  CEST-QUANTITY              PIC S9(9) COMP.
           05  CEST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CEST-CANCELLED-FLAG        PIC X.
           05  CEST-REMARKS               PIC X(120).
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-CONTACT-EMAIL         PIC X(80).
           05  CEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CEST-PERIL-CODE            PIC X(4).
           05  CEST-CREATED-BY            PIC X(12).
           05  CEST-FILLER          PIC X(23).
