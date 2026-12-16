      * ==================================================================
      * COPYBOOK : CONB04ZA - LEVANT BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB04ZA.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-TREATY-REF            PIC X(12).
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-INSURED-NAME          PIC X(60).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONB-PORT-OF-DISCHARGE     PIC X(5).
           05  CONB-PORT-OF-LOADING       PIC X(5).
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-FILLER          PIC X(38).
