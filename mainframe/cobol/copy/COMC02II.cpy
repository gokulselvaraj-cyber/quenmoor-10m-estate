      * ==================================================================
      * COPYBOOK : COMC02II - NORDIC CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC02II.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-PRIORITY              PIC S9(9) COMP.
           05  COMC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-SURVEYOR-REF          PIC X(12).
           05  COMC-VOYAGE-REF            PIC X(16).
           05  COMC-PORT-OF-DISCHARGE     PIC X(5).
           05  COMC-CREATED-TS            PIC X(26).
           05  COMC-CURRENCY-CODE         PIC X(3).
           05  COMC-CONTACT-EMAIL         PIC X(80).
           05  COMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMC-FILLER          PIC X(34).
