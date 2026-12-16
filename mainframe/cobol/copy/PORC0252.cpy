      * ==================================================================
      * COPYBOOK : PORC0252 - AMER CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC0252.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(12).
           05  PORC-UPDATED-TS            PIC X(26).
           05  PORC-SURVEYOR-REF          PIC X(12).
           05  PORC-APPROVED-FLAG         PIC X.
           05  PORC-LINE-COUNT            PIC S9(9) COMP.
           05  PORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORC-BROKER-REF            PIC X(14).
           05  PORC-PERIL-CODE            PIC X(4).
           05  PORC-PRIORITY              PIC S9(9) COMP.
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-CONTACT-EMAIL         PIC X(80).
           05  PORC-REMARKS               PIC X(120).
           05  PORC-FILLER          PIC X(30).
