      * ==================================================================
      * COPYBOOK : PREI04X5 - LEVANT INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI04X5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(16).
           05  PREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-PRIORITY              PIC S9(9) COMP.
           05  PREI-PORT-OF-LOADING       PIC X(5).
           05  PREI-SURVEYOR-REF          PIC X(12).
           05  PREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREI-CARGO-CLASS           PIC X(4).
           05  PREI-CANCELLED-FLAG        PIC X.
           05  PREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREI-FILLER          PIC X(33).
