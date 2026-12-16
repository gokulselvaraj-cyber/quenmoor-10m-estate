      * ==================================================================
      * COPYBOOK : AUDF040K - BALTIC FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF040K.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(12).
           05  AUDF-INSURED-NAME          PIC X(60).
           05  AUDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDF-CONTACT-EMAIL         PIC X(80).
           05  AUDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-PORT-OF-LOADING       PIC X(5).
           05  AUDF-STATUS-CODE           PIC X(3).
           05  AUDF-FILLER          PIC X(36).
