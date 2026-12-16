      * ==================================================================
      * COPYBOOK : INSM04YR - LEVANT MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM04YR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-FILLER          PIC X(19).
