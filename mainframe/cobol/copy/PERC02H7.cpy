      * ==================================================================
      * COPYBOOK : PERC02H7 - NORDIC CARGO PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERC02H7.
           05  PERC-REC-TYPE        PIC X(2).
           05  PERC-PERIL-NO              PIC X(12).
           05  PERC-CARGO-REF             PIC X(12).
           05  PERC-PORT-OF-DISCHARGE     PIC X(5).
           05  PERC-PRIORITY              PIC S9(9) COMP.
           05  PERC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERC-CONTACT-EMAIL         PIC X(80).
           05  PERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERC-BROKER-REF            PIC X(14).
           05  PERC-COUNTRY-CODE          PIC X(2).
           05  PERC-VESSEL-NAME           PIC X(40).
           05  PERC-INSURED-NAME          PIC X(60).
           05  PERC-FILLER          PIC X(35).
