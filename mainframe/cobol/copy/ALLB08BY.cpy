      * ==================================================================
      * COPYBOOK : ALLB08BY - GULF1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB08BY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-REMARKS               PIC X(120).
           05  ALLB-TREATY-REF            PIC X(12).
           05  ALLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-COUNTRY-CODE          PIC X(2).
           05  ALLB-INSURED-NAME          PIC X(60).
           05  ALLB-CREATED-BY            PIC X(12).
           05  ALLB-CONTACT-EMAIL         PIC X(80).
           05  ALLB-FILLER          PIC X(38).
