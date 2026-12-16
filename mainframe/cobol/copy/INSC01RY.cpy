      * ==================================================================
      * COPYBOOK : INSC01RY - AMER CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC01RY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-EFFECTIVE-DATE        PIC 9(8).
           05  INSC-EFFECTIVE-DATE-R REDEFINES INSC-EFFECTIVE-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(38).
