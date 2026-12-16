      * ==================================================================
      * COPYBOOK : ACCF03XA - BALTIC FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF03XA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-PERIL-CODE            PIC X(4).
           05  ACCF-CANCELLED-FLAG        PIC X.
           05  ACCF-CURRENCY-CODE         PIC X(3).
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-PRIORITY              PIC S9(9) COMP.
           05  ACCF-LINE-COUNT            PIC S9(9) COMP.
           05  ACCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCF-FILLER          PIC X(38).
