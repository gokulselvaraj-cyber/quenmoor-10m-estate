      * ==================================================================
      * COPYBOOK : RESO05R7 - APAC1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO05R7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(16).
           05  RESO-CONTACT-EMAIL         PIC X(80).
           05  RESO-CURRENCY-CODE         PIC X(3).
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-UPDATED-TS            PIC X(26).
           05  RESO-PORT-OF-LOADING       PIC X(5).
           05  RESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESO-CREATED-BY            PIC X(12).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-VESSEL-NAME           PIC X(40).
           05  RESO-PORT-OF-DISCHARGE     PIC X(5).
           05  RESO-CARGO-CLASS           PIC X(4).
           05  RESO-LIEN-FLAG             PIC X.
           05  RESO-FILLER          PIC X(35).
