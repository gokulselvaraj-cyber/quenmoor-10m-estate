      * ==================================================================
      * COPYBOOK : RETL0768 - NORDIC1LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL0768.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(12).
           05  RETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETL-PORT-OF-LOADING       PIC X(5).
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-VESSEL-NAME           PIC X(40).
           05  RETL-QUANTITY              PIC S9(9) COMP.
           05  RETL-CURRENCY-CODE         PIC X(3).
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETL-FILLER          PIC X(24).
