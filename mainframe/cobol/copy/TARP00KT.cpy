      * ==================================================================
      * COPYBOOK : TARP00KT - EMEA PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP00KT.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(16).
           05  TARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARP-SURVEYOR-REF          PIC X(12).
           05  TARP-BROKER-REF            PIC X(14).
           05  TARP-CONTACT-EMAIL         PIC X(80).
           05  TARP-UPDATED-TS            PIC X(26).
           05  TARP-PERIL-CODE            PIC X(4).
           05  TARP-FILLER          PIC X(21).
