      * ==================================================================
      * COPYBOOK : ACCF01PA - AMER FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF01PA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCF-EFFECTIVE-DATE        PIC 9(8).
           05  ACCF-EFFECTIVE-DATE-R REDEFINES ACCF-EFFECTIVE-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-CURRENCY-CODE         PIC X(3).
           05  ACCF-BROKER-REF            PIC X(14).
           05  ACCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCF-CARGO-CLASS           PIC X(4).
           05  ACCF-TREATY-REF            PIC X(12).
           05  ACCF-FILLER          PIC X(38).
