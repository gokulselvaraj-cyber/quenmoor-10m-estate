      * ==================================================================
      * COPYBOOK : PORL02F2 - NORDIC LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL02F2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(12).
           05  PORL-UPDATED-TS            PIC X(26).
           05  PORL-PORT-OF-DISCHARGE     PIC X(5).
           05  PORL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-TREATY-REF            PIC X(12).
           05  PORL-REMARKS               PIC X(120).
           05  PORL-CONTACT-EMAIL         PIC X(80).
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-PERIL-CODE            PIC X(4).
           05  PORL-CREATED-TS            PIC X(26).
           05  PORL-CREATED-BY            PIC X(12).
           05  PORL-FILLER          PIC X(30).
