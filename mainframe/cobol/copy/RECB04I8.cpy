      * ==================================================================
      * COPYBOOK : RECB04I8 - LEVANT BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB04I8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(10).
           05  RECB-TREATY-REF            PIC X(12).
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-SETTLEMENT-DATE       PIC 9(8).
           05  RECB-SETTLEMENT-DATE-R REDEFINES RECB-SETTLEMENT-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-FILLER          PIC X(24).
