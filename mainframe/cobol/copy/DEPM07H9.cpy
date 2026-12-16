      * ==================================================================
      * COPYBOOK : DEPM07H9 - IBERIA1MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM07H9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(12).
           05  DEPM-QUANTITY              PIC S9(9) COMP.
           05  DEPM-STATUS-CODE           PIC X(3).
           05  DEPM-CONTACT-EMAIL         PIC X(80).
           05  DEPM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-SURVEYOR-REF          PIC X(12).
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-PERIL-CODE            PIC X(4).
           05  DEPM-FILLER          PIC X(37).
