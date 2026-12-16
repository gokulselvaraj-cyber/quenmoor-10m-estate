      * ==================================================================
      * COPYBOOK : ALLI00TY - EMEA INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI00TY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(10).
           05  ALLI-CURRENCY-CODE         PIC X(3).
           05  ALLI-INSURED-NAME          PIC X(60).
           05  ALLI-COUNTRY-CODE          PIC X(2).
           05  ALLI-CREATED-TS            PIC X(26).
           05  ALLI-CONTACT-EMAIL         PIC X(80).
           05  ALLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLI-CARGO-CLASS           PIC X(4).
           05  ALLI-PRIORITY              PIC S9(9) COMP.
           05  ALLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
