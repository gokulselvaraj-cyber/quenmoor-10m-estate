      * ==================================================================
      * COPYBOOK : RECT036Z - IBERIA TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT036Z.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-VOYAGE-REF            PIC X(16).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-FILLER          PIC X(27).
