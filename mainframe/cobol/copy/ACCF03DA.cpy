      * ==================================================================
      * COPYBOOK : ACCF03DA - GULF FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF03DA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCF-PERIL-CODE            PIC X(4).
           05  ACCF-COUNTRY-CODE          PIC X(2).
           05  ACCF-TREATY-REF            PIC X(12).
           05  ACCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCF-VOYAGE-REF            PIC X(16).
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-LINE-COUNT            PIC S9(9) COMP.
           05  ACCF-FILLER          PIC X(38).
