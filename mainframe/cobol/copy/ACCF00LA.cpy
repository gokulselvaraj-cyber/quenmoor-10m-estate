      * ==================================================================
      * COPYBOOK : ACCF00LA - EMEA FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF00LA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(16).
           05  ACCF-VESSEL-NAME           PIC X(40).
           05  ACCF-QUANTITY              PIC S9(9) COMP.
           05  ACCF-SURVEYOR-REF          PIC X(12).
           05  ACCF-EXPIRY-DATE           PIC 9(8).
           05  ACCF-EXPIRY-DATE-R REDEFINES ACCF-EXPIRY-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-TREATY-REF            PIC X(12).
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-LINE-COUNT            PIC S9(9) COMP.
           05  ACCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-CURRENCY-CODE         PIC X(3).
           05  ACCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-FILLER          PIC X(38).
