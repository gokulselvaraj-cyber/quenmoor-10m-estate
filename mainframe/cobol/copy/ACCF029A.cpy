      * ==================================================================
      * COPYBOOK : ACCF029A - NORDIC FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF029A.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(16).
           05  ACCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCF-QUANTITY              PIC S9(9) COMP.
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-PRIORITY              PIC S9(9) COMP.
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-PERIL-CODE            PIC X(4).
           05  ACCF-APPROVED-FLAG         PIC X.
           05  ACCF-SURVEYOR-REF          PIC X(12).
           05  ACCF-LIEN-FLAG             PIC X.
           05  ACCF-FILLER          PIC X(38).
