      * ==================================================================
      * COPYBOOK : TARM04VT - LEVANT MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM04VT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-CONTACT-EMAIL         PIC X(80).
           05  TARM-CREATED-BY            PIC X(12).
           05  TARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-REMARKS               PIC X(120).
           05  TARM-BROKER-REF            PIC X(14).
           05  TARM-APPROVED-FLAG         PIC X.
           05  TARM-INSURED-NAME          PIC X(60).
           05  TARM-FILLER          PIC X(33).
