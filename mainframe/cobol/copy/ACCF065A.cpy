      * ==================================================================
      * COPYBOOK : ACCF065A - AMER1FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF065A.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(16).
           05  ACCF-CONTACT-EMAIL         PIC X(80).
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-BROKER-REF            PIC X(14).
           05  ACCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-SURVEYOR-REF          PIC X(12).
           05  ACCF-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-CARGO-CLASS           PIC X(4).
           05  ACCF-FILLER          PIC X(38).
