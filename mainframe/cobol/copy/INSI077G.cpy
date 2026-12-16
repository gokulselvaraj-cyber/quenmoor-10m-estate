      * ==================================================================
      * COPYBOOK : INSI077G - NORDIC1INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI077G.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(20).
