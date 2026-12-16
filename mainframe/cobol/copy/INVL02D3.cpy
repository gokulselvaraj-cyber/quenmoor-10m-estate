      * ==================================================================
      * COPYBOOK : INVL02D3 - NORDIC LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL02D3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(12).
           05  INVL-CONTACT-EMAIL         PIC X(80).
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-UPDATED-TS            PIC X(26).
           05  INVL-SURVEYOR-REF          PIC X(12).
           05  INVL-CREATED-TS            PIC X(26).
           05  INVL-APPROVED-FLAG         PIC X.
           05  INVL-FILLER          PIC X(31).
