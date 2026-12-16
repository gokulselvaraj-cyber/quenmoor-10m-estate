      * ==================================================================
      * COPYBOOK : PERB07W7 - GULF1BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB07W7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(12).
           05  PERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERB-LIEN-FLAG             PIC X.
           05  PERB-COUNTRY-CODE          PIC X(2).
           05  PERB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERB-CARGO-CLASS           PIC X(4).
           05  PERB-APPROVED-FLAG         PIC X.
           05  PERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-PORT-OF-DISCHARGE     PIC X(5).
           05  PERB-FILLER          PIC X(23).
