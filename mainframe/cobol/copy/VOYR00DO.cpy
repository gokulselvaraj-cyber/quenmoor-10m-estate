      * ==================================================================
      * COPYBOOK : VOYR00DO - REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR00DO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(16).
           05  VOYR-CREATED-TS            PIC X(26).
           05  VOYR-PORT-OF-LOADING       PIC X(5).
           05  VOYR-EXPIRY-DATE           PIC 9(8).
           05  VOYR-EXPIRY-DATE-R REDEFINES VOYR-EXPIRY-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-CARGO-CLASS           PIC X(4).
           05  VOYR-APPROVED-FLAG         PIC X.
           05  VOYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYR-LINE-COUNT            PIC S9(9) COMP.
           05  VOYR-LIEN-FLAG             PIC X.
           05  VOYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYR-VOYAGE-REF            PIC X(16).
           05  VOYR-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYR-FILLER          PIC X(28).
