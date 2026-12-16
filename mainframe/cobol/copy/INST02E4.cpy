      * ==================================================================
      * COPYBOOK : INST02E4 - NORDIC TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST02E4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-TREATY-REF            PIC X(12).
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-BROKER-REF            PIC X(14).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-PORT-OF-LOADING       PIC X(5).
           05  INST-FILLER          PIC X(20).
