      * ==================================================================
      * COPYBOOK : ACCF02TA - IBERIA FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF02TA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(10).
           05  ACCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-QUANTITY              PIC S9(9) COMP.
           05  ACCF-VESSEL-NAME           PIC X(40).
           05  ACCF-BROKER-REF            PIC X(14).
           05  ACCF-CARGO-CLASS           PIC X(4).
           05  ACCF-APPROVED-FLAG         PIC X.
           05  ACCF-EXPIRY-DATE           PIC 9(8).
           05  ACCF-EXPIRY-DATE-R REDEFINES ACCF-EXPIRY-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-FILLER          PIC X(38).
