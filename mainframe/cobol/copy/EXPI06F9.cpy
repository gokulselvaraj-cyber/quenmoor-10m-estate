      * ==================================================================
      * COPYBOOK : EXPI06F9 - AMER1INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI06F9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(10).
           05  EXPI-SURVEYOR-REF          PIC X(12).
           05  EXPI-CURRENCY-CODE         PIC X(3).
           05  EXPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPI-TREATY-REF            PIC X(12).
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-PRIORITY              PIC S9(9) COMP.
           05  EXPI-REMARKS               PIC X(120).
           05  EXPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-VOYAGE-REF            PIC X(16).
           05  EXPI-LIEN-FLAG             PIC X.
           05  EXPI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPI-FILLER          PIC X(37).
