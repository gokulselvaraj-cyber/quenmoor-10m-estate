      * ==================================================================
      * COPYBOOK : MANM06TB - NORDIC1MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM06TB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(12).
           05  MANM-CREATED-BY            PIC X(12).
           05  MANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANM-CONTACT-EMAIL         PIC X(80).
           05  MANM-PRIORITY              PIC S9(9) COMP.
           05  MANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANM-LINE-COUNT            PIC S9(9) COMP.
           05  MANM-VOYAGE-REF            PIC X(16).
           05  MANM-PORT-OF-DISCHARGE     PIC X(5).
           05  MANM-TREATY-REF            PIC X(12).
           05  MANM-FILLER          PIC X(39).
