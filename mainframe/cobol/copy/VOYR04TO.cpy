      * ==================================================================
      * COPYBOOK : VOYR04TO - LEVANT REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR04TO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(12).
           05  VOYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYR-CREATED-BY            PIC X(12).
           05  VOYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYR-VESSEL-NAME           PIC X(40).
           05  VOYR-CURRENCY-CODE         PIC X(3).
           05  VOYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYR-CREATED-TS            PIC X(26).
           05  VOYR-LINE-COUNT            PIC S9(9) COMP.
           05  VOYR-LIEN-FLAG             PIC X.
           05  VOYR-FILLER          PIC X(28).
