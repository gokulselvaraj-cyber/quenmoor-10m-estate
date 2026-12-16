      * ==================================================================
      * COPYBOOK : VOYP058O - EMEA1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP058O.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(12).
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYP-SURVEYOR-REF          PIC X(12).
           05  VOYP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-CONTACT-EMAIL         PIC X(80).
           05  VOYP-TREATY-REF            PIC X(12).
           05  VOYP-VOYAGE-REF            PIC X(16).
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-FILLER          PIC X(16).
