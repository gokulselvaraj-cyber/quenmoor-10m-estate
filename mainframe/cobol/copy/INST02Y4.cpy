      * ==================================================================
      * COPYBOOK : INST02Y4 - IBERIA TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST02Y4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-QUANTITY              PIC S9(9) COMP.
           05  INST-TREATY-REF            PIC X(12).
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-FILLER          PIC X(20).
