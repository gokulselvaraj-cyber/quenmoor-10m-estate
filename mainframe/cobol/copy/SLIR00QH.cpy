      * ==================================================================
      * COPYBOOK : SLIR00QH - EMEA REINSURANCE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIR00QH.
           05  SLIR-REC-TYPE        PIC X(2).
           05  SLIR-SLIP-NO               PIC X(12).
           05  SLIR-REINSURANCE-REF       PIC X(10).
           05  SLIR-COUNTRY-CODE          PIC X(2).
           05  SLIR-LINE-COUNT            PIC S9(9) COMP.
           05  SLIR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIR-CREATED-BY            PIC X(12).
           05  SLIR-QUANTITY              PIC S9(9) COMP.
           05  SLIR-STATUS-CODE           PIC X(3).
           05  SLIR-CONTACT-EMAIL         PIC X(80).
           05  SLIR-VESSEL-NAME           PIC X(40).
           05  SLIR-PERIL-CODE            PIC X(4).
           05  SLIR-PORT-OF-LOADING       PIC X(5).
           05  SLIR-FILLER          PIC X(33).
