      * ==================================================================
      * COPYBOOK : LINO01DU - APAC OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO01DU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(16).
           05  LINO-LIEN-FLAG             PIC X.
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-UPDATED-TS            PIC X(26).
           05  LINO-PRIORITY              PIC S9(9) COMP.
           05  LINO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-VESSEL-NAME           PIC X(40).
           05  LINO-VOYAGE-REF            PIC X(16).
           05  LINO-INSURED-NAME          PIC X(60).
           05  LINO-CONTACT-EMAIL         PIC X(80).
           05  LINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINO-CARGO-CLASS           PIC X(4).
           05  LINO-FILLER          PIC X(34).
