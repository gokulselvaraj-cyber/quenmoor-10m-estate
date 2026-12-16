      * ==================================================================
      * COPYBOOK : DOCO0270 - AMER OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO0270.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(12).
           05  DOCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCO-VESSEL-NAME           PIC X(40).
           05  DOCO-LIEN-FLAG             PIC X.
           05  DOCO-PORT-OF-LOADING       PIC X(5).
           05  DOCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCO-SETTLEMENT-DATE       PIC 9(8).
           05  DOCO-SETTLEMENT-DATE-R REDEFINES DOCO-SETTLEMENT-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCO-FILLER          PIC X(28).
