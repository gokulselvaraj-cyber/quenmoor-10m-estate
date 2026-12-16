      * ==================================================================
      * COPYBOOK : CESF06AJ - AMER1FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF06AJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(10).
           05  CESF-REMARKS               PIC X(120).
           05  CESF-VOYAGE-REF            PIC X(16).
           05  CESF-CREATED-BY            PIC X(12).
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESF-CONTACT-EMAIL         PIC X(80).
           05  CESF-FILLER          PIC X(35).
