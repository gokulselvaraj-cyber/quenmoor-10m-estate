      * ==================================================================
      * COPYBOOK : VOYO00IO - OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO00IO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYO-QUANTITY              PIC S9(9) COMP.
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-VOYAGE-REF            PIC X(16).
           05  VOYO-FILLER          PIC X(16).
