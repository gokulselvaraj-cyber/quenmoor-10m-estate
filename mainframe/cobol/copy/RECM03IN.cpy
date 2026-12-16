      * ==================================================================
      * COPYBOOK : RECM03IN - GULF MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM03IN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(16).
           05  RECM-STATUS-CODE           PIC X(3).
           05  RECM-CANCELLED-FLAG        PIC X.
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-LIEN-FLAG             PIC X.
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-FILLER          PIC X(39).
