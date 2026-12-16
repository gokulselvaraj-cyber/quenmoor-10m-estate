      * ==================================================================
      * COPYBOOK : DEPB04GX - LEVANT BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB04GX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(12).
           05  DEPB-EFFECTIVE-DATE        PIC 9(8).
           05  DEPB-EFFECTIVE-DATE-R REDEFINES DEPB-EFFECTIVE-DATE.
               10  DEPB-YYYY  PIC 9(4).
               10  DEPB-MM    PIC 99.
               10  DEPB-DD    PIC 99.
           05  DEPB-VESSEL-NAME           PIC X(40).
           05  DEPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPB-PRIORITY              PIC S9(9) COMP.
           05  DEPB-CARGO-CLASS           PIC X(4).
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPB-TREATY-REF            PIC X(12).
           05  DEPB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPB-APPROVED-FLAG         PIC X.
           05  DEPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPB-FILLER          PIC X(25).
