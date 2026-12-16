      * ==================================================================
      * COPYBOOK : INVM03UF - GULF MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM03UF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(12).
           05  INVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVM-TREATY-REF            PIC X(12).
           05  INVM-BROKER-REF            PIC X(14).
           05  INVM-PRIORITY              PIC S9(9) COMP.
           05  INVM-PERIL-CODE            PIC X(4).
           05  INVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVM-CREATED-BY            PIC X(12).
           05  INVM-EXPIRY-DATE           PIC 9(8).
           05  INVM-EXPIRY-DATE-R REDEFINES INVM-EXPIRY-DATE.
               10  INVM-YYYY  PIC 9(4).
               10  INVM-MM    PIC 99.
               10  INVM-DD    PIC 99.
           05  INVM-APPROVED-FLAG         PIC X.
           05  INVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-VOYAGE-REF            PIC X(16).
           05  INVM-SURVEYOR-REF          PIC X(12).
           05  INVM-FILLER          PIC X(31).
