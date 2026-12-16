      * ==================================================================
      * COPYBOOK : VOYR021O - AMER REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR021O.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(10).
           05  VOYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYR-PRIORITY              PIC S9(9) COMP.
           05  VOYR-SETTLEMENT-DATE       PIC 9(8).
           05  VOYR-SETTLEMENT-DATE-R REDEFINES VOYR-SETTLEMENT-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-CANCELLED-FLAG        PIC X.
           05  VOYR-EXPIRY-DATE           PIC 9(8).
           05  VOYR-EXPIRY-DATE-R REDEFINES VOYR-EXPIRY-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYR-LIEN-FLAG             PIC X.
           05  VOYR-TREATY-REF            PIC X(12).
           05  VOYR-BROKER-REF            PIC X(14).
           05  VOYR-LINE-COUNT            PIC S9(9) COMP.
           05  VOYR-FILLER          PIC X(28).
