      * ==================================================================
      * COPYBOOK : PERB01S7 - AMER BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB01S7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(16).
           05  PERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERB-UPDATED-TS            PIC X(26).
           05  PERB-QUANTITY              PIC S9(9) COMP.
           05  PERB-PORT-OF-LOADING       PIC X(5).
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-SETTLEMENT-DATE       PIC 9(8).
           05  PERB-SETTLEMENT-DATE-R REDEFINES PERB-SETTLEMENT-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERB-CARGO-CLASS           PIC X(4).
           05  PERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERB-PERIL-CODE            PIC X(4).
           05  PERB-FILLER          PIC X(23).
