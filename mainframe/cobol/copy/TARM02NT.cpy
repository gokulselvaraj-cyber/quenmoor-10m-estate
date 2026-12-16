      * ==================================================================
      * COPYBOOK : TARM02NT - NORDIC MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM02NT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-UPDATED-TS            PIC X(26).
           05  TARM-LINE-COUNT            PIC S9(9) COMP.
           05  TARM-LIEN-FLAG             PIC X.
           05  TARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARM-PORT-OF-LOADING       PIC X(5).
           05  TARM-PRIORITY              PIC S9(9) COMP.
           05  TARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARM-FILLER          PIC X(33).
