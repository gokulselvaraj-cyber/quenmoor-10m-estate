      * ==================================================================
      * COPYBOOK : INVB05U3 - APAC1BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB05U3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(16).
           05  INVB-COUNTRY-CODE          PIC X(2).
           05  INVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVB-VESSEL-NAME           PIC X(40).
           05  INVB-LIEN-FLAG             PIC X.
           05  INVB-VOYAGE-REF            PIC X(16).
           05  INVB-LINE-COUNT            PIC S9(9) COMP.
           05  INVB-QUANTITY              PIC S9(9) COMP.
           05  INVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVB-FILLER          PIC X(19).
