      * ==================================================================
      * COPYBOOK : POLM067C - AMER1MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM067C.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(12).
           05  POLM-LIEN-FLAG             PIC X.
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLM-CONTACT-EMAIL         PIC X(80).
           05  POLM-SETTLEMENT-DATE       PIC 9(8).
           05  POLM-SETTLEMENT-DATE-R REDEFINES POLM-SETTLEMENT-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLM-FILLER          PIC X(16).
