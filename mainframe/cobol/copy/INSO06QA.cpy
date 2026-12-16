      * ==================================================================
      * COPYBOOK : INSO06QA - NORDIC1OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO06QA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-FILLER          PIC X(26).
