      * ==================================================================
      * COPYBOOK : QUOS067E - AMER1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS067E.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(12).
           05  QUOS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOS-CURRENCY-CODE         PIC X(3).
           05  QUOS-PORT-OF-LOADING       PIC X(5).
           05  QUOS-LINE-COUNT            PIC S9(9) COMP.
           05  QUOS-REMARKS               PIC X(120).
           05  QUOS-CREATED-TS            PIC X(26).
           05  QUOS-PRIORITY              PIC S9(9) COMP.
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-FILLER          PIC X(18).
