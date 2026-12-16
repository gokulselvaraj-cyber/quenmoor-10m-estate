      * ==================================================================
      * COPYBOOK : POLI02X0 - IBERIA INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI02X0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(10).
           05  POLI-CREATED-TS            PIC X(26).
           05  POLI-CONTACT-EMAIL         PIC X(80).
           05  POLI-LIEN-FLAG             PIC X.
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLI-PERIL-CODE            PIC X(4).
           05  POLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLI-APPROVED-FLAG         PIC X.
           05  POLI-FILLER          PIC X(28).
