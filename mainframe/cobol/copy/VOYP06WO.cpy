      * ==================================================================
      * COPYBOOK : VOYP06WO - NORDIC1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP06WO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYP-CONTACT-EMAIL         PIC X(80).
           05  VOYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYP-LIEN-FLAG             PIC X.
           05  VOYP-STATUS-CODE           PIC X(3).
           05  VOYP-FILLER          PIC X(16).
