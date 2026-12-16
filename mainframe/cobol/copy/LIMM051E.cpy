      * ==================================================================
      * COPYBOOK : LIMM051E - EMEA1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM051E.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(12).
           05  LIMM-CONTACT-EMAIL         PIC X(80).
           05  LIMM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMM-TREATY-REF            PIC X(12).
           05  LIMM-STATUS-CODE           PIC X(3).
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-APPROVED-FLAG         PIC X.
           05  LIMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-FILLER          PIC X(18).
