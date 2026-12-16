      * ==================================================================
      * COPYBOOK : INVF00VR - EMEA FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF00VR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(12).
           05  INVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-VOYAGE-REF            PIC X(16).
           05  INVF-LIEN-FLAG             PIC X.
           05  INVF-LINE-COUNT            PIC S9(9) COMP.
           05  INVF-BROKER-REF            PIC X(14).
           05  INVF-CURRENCY-CODE         PIC X(3).
           05  INVF-COUNTRY-CODE          PIC X(2).
           05  INVF-FILLER          PIC X(31).
