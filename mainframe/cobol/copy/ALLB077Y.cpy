      * ==================================================================
      * COPYBOOK : ALLB077Y - NORDIC1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB077Y.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-PRIORITY              PIC S9(9) COMP.
           05  ALLB-CONTACT-EMAIL         PIC X(80).
           05  ALLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLB-LINE-COUNT            PIC S9(9) COMP.
           05  ALLB-SURVEYOR-REF          PIC X(12).
           05  ALLB-COUNTRY-CODE          PIC X(2).
           05  ALLB-FILLER          PIC X(38).
