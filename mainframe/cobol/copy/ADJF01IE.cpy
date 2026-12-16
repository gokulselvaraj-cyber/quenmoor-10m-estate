      * ==================================================================
      * COPYBOOK : ADJF01IE - APAC FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF01IE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJF-CURRENCY-CODE         PIC X(3).
           05  ADJF-VOYAGE-REF            PIC X(16).
           05  ADJF-CONTACT-EMAIL         PIC X(80).
           05  ADJF-LINE-COUNT            PIC S9(9) COMP.
           05  ADJF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJF-APPROVED-FLAG         PIC X.
           05  ADJF-FILLER          PIC X(30).
