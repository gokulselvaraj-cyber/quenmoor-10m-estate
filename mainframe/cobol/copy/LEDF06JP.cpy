      * ==================================================================
      * COPYBOOK : LEDF06JP - AMER1FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF06JP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(16).
           05  LEDF-SURVEYOR-REF          PIC X(12).
           05  LEDF-CARGO-CLASS           PIC X(4).
           05  LEDF-COUNTRY-CODE          PIC X(2).
           05  LEDF-VOYAGE-REF            PIC X(16).
           05  LEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDF-CONTACT-EMAIL         PIC X(80).
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-APPROVED-FLAG         PIC X.
           05  LEDF-FILLER          PIC X(29).
