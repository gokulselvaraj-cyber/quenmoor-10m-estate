      * ==================================================================
      * COPYBOOK : EXCB06ZF - NORDIC1BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB06ZF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-COUNTRY-CODE          PIC X(2).
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-CREATED-TS            PIC X(26).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-APPROVED-FLAG         PIC X.
           05  EXCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-LINE-COUNT            PIC S9(9) COMP.
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCB-SURVEYOR-REF          PIC X(12).
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-FILLER          PIC X(19).
