      * ==================================================================
      * COPYBOOK : CLAT02UI - IBERIA TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT02UI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAT-BROKER-REF            PIC X(14).
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-COUNTRY-CODE          PIC X(2).
           05  CLAT-FILLER          PIC X(34).
