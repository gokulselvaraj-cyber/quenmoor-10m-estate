      * ==================================================================
      * COPYBOOK : EXCS03Z3 - BALTIC STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS03Z3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-PORT-OF-LOADING       PIC X(5).
           05  EXCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-FILLER          PIC X(31).
