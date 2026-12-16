      * ==================================================================
      * COPYBOOK : LEDM016D - APAC MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM016D.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDM-APPROVED-FLAG         PIC X.
           05  LEDM-STATUS-CODE           PIC X(3).
           05  LEDM-CONTACT-EMAIL         PIC X(80).
           05  LEDM-CANCELLED-FLAG        PIC X.
           05  LEDM-INSURED-NAME          PIC X(60).
           05  LEDM-BROKER-REF            PIC X(14).
           05  LEDM-CARGO-CLASS           PIC X(4).
           05  LEDM-VOYAGE-REF            PIC X(16).
           05  LEDM-FILLER          PIC X(29).
