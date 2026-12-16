      * ==================================================================
      * COPYBOOK : SURB07GS - IBERIA1BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB07GS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(10).
           05  SURB-PRIORITY              PIC S9(9) COMP.
           05  SURB-PORT-OF-DISCHARGE     PIC X(5).
           05  SURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURB-EXPIRY-DATE           PIC 9(8).
           05  SURB-EXPIRY-DATE-R REDEFINES SURB-EXPIRY-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-REMARKS               PIC X(120).
           05  SURB-CONTACT-EMAIL         PIC X(80).
           05  SURB-SURVEYOR-REF          PIC X(12).
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURB-APPROVED-FLAG         PIC X.
           05  SURB-FILLER          PIC X(20).
