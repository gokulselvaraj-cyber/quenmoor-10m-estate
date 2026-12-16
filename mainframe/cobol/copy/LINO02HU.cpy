      * ==================================================================
      * COPYBOOK : LINO02HU - NORDIC OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO02HU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(12).
           05  LINO-CREATED-TS            PIC X(26).
           05  LINO-LIEN-FLAG             PIC X.
           05  LINO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINO-QUANTITY              PIC S9(9) COMP.
           05  LINO-REMARKS               PIC X(120).
           05  LINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-LINE-COUNT            PIC S9(9) COMP.
           05  LINO-UPDATED-TS            PIC X(26).
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-BROKER-REF            PIC X(14).
           05  LINO-FILLER          PIC X(34).
