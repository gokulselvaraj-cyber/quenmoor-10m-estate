      * ==================================================================
      * COPYBOOK : CLAT06E1 - AMER1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT06E1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-REMARKS               PIC X(120).
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-FILLER          PIC X(17).
