      * ==================================================================
      * COPYBOOK : SALI05UL - APAC1INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI05UL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-PRIORITY              PIC S9(9) COMP.
           05  SALI-CARGO-CLASS           PIC X(4).
           05  SALI-SURVEYOR-REF          PIC X(12).
           05  SALI-PORT-OF-DISCHARGE     PIC X(5).
           05  SALI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-LINE-COUNT            PIC S9(9) COMP.
           05  SALI-VOYAGE-REF            PIC X(16).
           05  SALI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALI-QUANTITY              PIC S9(9) COMP.
           05  SALI-VESSEL-NAME           PIC X(40).
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-FILLER          PIC X(37).
