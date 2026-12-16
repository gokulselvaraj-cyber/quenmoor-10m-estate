      * ==================================================================
      * COPYBOOK : RETF02CW - NORDIC FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF02CW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(16).
           05  RETF-LIEN-FLAG             PIC X.
           05  RETF-VOYAGE-REF            PIC X(16).
           05  RETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETF-BROKER-REF            PIC X(14).
           05  RETF-CARGO-CLASS           PIC X(4).
           05  RETF-SURVEYOR-REF          PIC X(12).
           05  RETF-SETTLEMENT-DATE       PIC 9(8).
           05  RETF-SETTLEMENT-DATE-R REDEFINES RETF-SETTLEMENT-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETF-APPROVED-FLAG         PIC X.
           05  RETF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETF-QUANTITY              PIC S9(9) COMP.
           05  RETF-FILLER          PIC X(24).
