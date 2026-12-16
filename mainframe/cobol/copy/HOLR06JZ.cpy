      * ==================================================================
      * COPYBOOK : HOLR06JZ - AMER1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR06JZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(16).
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-PRIORITY              PIC S9(9) COMP.
           05  HOLR-VOYAGE-REF            PIC X(16).
           05  HOLR-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLR-CONTACT-EMAIL         PIC X(80).
           05  HOLR-EXPIRY-DATE           PIC 9(8).
           05  HOLR-EXPIRY-DATE-R REDEFINES HOLR-EXPIRY-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-CREATED-BY            PIC X(12).
           05  HOLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-FILLER          PIC X(39).
