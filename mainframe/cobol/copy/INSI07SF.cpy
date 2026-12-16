      * ==================================================================
      * COPYBOOK : INSI07SF - GULF1INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI07SF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-FILLER          PIC X(31).
