      * ==================================================================
      * COPYBOOK : CLAO04CP - BALTIC OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO04CP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(16).
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-PORT-OF-LOADING       PIC X(5).
           05  CLAO-BROKER-REF            PIC X(14).
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-FILLER          PIC X(17).
