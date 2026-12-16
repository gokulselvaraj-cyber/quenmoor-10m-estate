      * ==================================================================
      * COPYBOOK : SLIB06C5 - AMER1BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB06C5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(16).
           05  SLIB-INSURED-NAME          PIC X(60).
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-CARGO-CLASS           PIC X(4).
           05  SLIB-STATUS-CODE           PIC X(3).
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIB-EFFECTIVE-DATE        PIC 9(8).
           05  SLIB-EFFECTIVE-DATE-R REDEFINES SLIB-EFFECTIVE-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-FILLER          PIC X(21).
