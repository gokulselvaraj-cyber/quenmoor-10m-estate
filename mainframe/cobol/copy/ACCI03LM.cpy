      * ==================================================================
      * COPYBOOK : ACCI03LM - GULF INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI03LM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(12).
           05  ACCI-CONTACT-EMAIL         PIC X(80).
           05  ACCI-SETTLEMENT-DATE       PIC 9(8).
           05  ACCI-SETTLEMENT-DATE-R REDEFINES ACCI-SETTLEMENT-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-PORT-OF-LOADING       PIC X(5).
           05  ACCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-TREATY-REF            PIC X(12).
           05  ACCI-APPROVED-FLAG         PIC X.
           05  ACCI-QUANTITY              PIC S9(9) COMP.
           05  ACCI-PERIL-CODE            PIC X(4).
           05  ACCI-CARGO-CLASS           PIC X(4).
           05  ACCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCI-FILLER          PIC X(26).
