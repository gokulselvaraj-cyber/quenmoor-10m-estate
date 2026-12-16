      * ==================================================================
      * COPYBOOK : VOYP06CO - AMER1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP06CO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(10).
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-TREATY-REF            PIC X(12).
           05  VOYP-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYP-EXPIRY-DATE           PIC 9(8).
           05  VOYP-EXPIRY-DATE-R REDEFINES VOYP-EXPIRY-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-BROKER-REF            PIC X(14).
           05  VOYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYP-PRIORITY              PIC S9(9) COMP.
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-FILLER          PIC X(16).
