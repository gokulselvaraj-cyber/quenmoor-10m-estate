      * ==================================================================
      * COPYBOOK : AUDL039W - IBERIA LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL039W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(16).
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-QUANTITY              PIC S9(9) COMP.
           05  AUDL-CURRENCY-CODE         PIC X(3).
           05  AUDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDL-PRIORITY              PIC S9(9) COMP.
           05  AUDL-VOYAGE-REF            PIC X(16).
           05  AUDL-FILLER          PIC X(36).
