      * ==================================================================
      * COPYBOOK : MANC065Z - AMER1CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC065Z.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(16).
           05  MANC-VOYAGE-REF            PIC X(16).
           05  MANC-STATUS-CODE           PIC X(3).
           05  MANC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANC-LIEN-FLAG             PIC X.
           05  MANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANC-CANCELLED-FLAG        PIC X.
           05  MANC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-FILLER          PIC X(39).
