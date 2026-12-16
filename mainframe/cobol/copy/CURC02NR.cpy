      * ==================================================================
      * COPYBOOK : CURC02NR - NORDIC CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC02NR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(16).
           05  CURC-PRIORITY              PIC S9(9) COMP.
           05  CURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURC-TREATY-REF            PIC X(12).
           05  CURC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURC-BROKER-REF            PIC X(14).
           05  CURC-CREATED-BY            PIC X(12).
           05  CURC-STATUS-CODE           PIC X(3).
           05  CURC-COUNTRY-CODE          PIC X(2).
           05  CURC-FILLER          PIC X(31).
