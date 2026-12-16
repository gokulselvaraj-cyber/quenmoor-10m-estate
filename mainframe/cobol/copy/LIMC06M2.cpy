      * ==================================================================
      * COPYBOOK : LIMC06M2 - AMER1CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC06M2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(16).
           05  LIMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMC-SETTLEMENT-DATE       PIC 9(8).
           05  LIMC-SETTLEMENT-DATE-R REDEFINES LIMC-SETTLEMENT-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-TREATY-REF            PIC X(12).
           05  LIMC-VOYAGE-REF            PIC X(16).
           05  LIMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMC-VESSEL-NAME           PIC X(40).
           05  LIMC-PORT-OF-LOADING       PIC X(5).
           05  LIMC-UPDATED-TS            PIC X(26).
           05  LIMC-CONTACT-EMAIL         PIC X(80).
           05  LIMC-FILLER          PIC X(18).
