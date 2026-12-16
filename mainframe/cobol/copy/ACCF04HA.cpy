      * ==================================================================
      * COPYBOOK : ACCF04HA - LEVANT FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF04HA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-UPDATED-TS            PIC X(26).
           05  ACCF-CURRENCY-CODE         PIC X(3).
           05  ACCF-TREATY-REF            PIC X(12).
           05  ACCF-CANCELLED-FLAG        PIC X.
           05  ACCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-VOYAGE-REF            PIC X(16).
           05  ACCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-CARGO-CLASS           PIC X(4).
           05  ACCF-CREATED-BY            PIC X(12).
           05  ACCF-PRIORITY              PIC S9(9) COMP.
           05  ACCF-SETTLEMENT-DATE       PIC 9(8).
           05  ACCF-SETTLEMENT-DATE-R REDEFINES ACCF-SETTLEMENT-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-FILLER          PIC X(38).
