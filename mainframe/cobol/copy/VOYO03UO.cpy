      * ==================================================================
      * COPYBOOK : VOYO03UO - GULF OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO03UO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(10).
           05  VOYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYO-EXPIRY-DATE           PIC 9(8).
           05  VOYO-EXPIRY-DATE-R REDEFINES VOYO-EXPIRY-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-BROKER-REF            PIC X(14).
           05  VOYO-LIEN-FLAG             PIC X.
           05  VOYO-LINE-COUNT            PIC S9(9) COMP.
           05  VOYO-PORT-OF-LOADING       PIC X(5).
           05  VOYO-VESSEL-NAME           PIC X(40).
           05  VOYO-QUANTITY              PIC S9(9) COMP.
           05  VOYO-FILLER          PIC X(16).
