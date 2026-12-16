      * ==================================================================
      * COPYBOOK : CARR028W - NORDIC REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR028W.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(10).
           05  CARR-EXPIRY-DATE           PIC 9(8).
           05  CARR-EXPIRY-DATE-R REDEFINES CARR-EXPIRY-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARR-PORT-OF-DISCHARGE     PIC X(5).
           05  CARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-SURVEYOR-REF          PIC X(12).
           05  CARR-LIEN-FLAG             PIC X.
           05  CARR-REMARKS               PIC X(120).
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-PRIORITY              PIC S9(9) COMP.
           05  CARR-FILLER          PIC X(24).
