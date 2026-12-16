      * ==================================================================
      * COPYBOOK : EXPM06DL - AMER1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM06DL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-VOYAGE-REF            PIC X(16).
           05  EXPM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPM-PRIORITY              PIC S9(9) COMP.
           05  EXPM-LINE-COUNT            PIC S9(9) COMP.
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-FILLER          PIC X(25).
