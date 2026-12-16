      * ==================================================================
      * COPYBOOK : QUOM01O2 - AMER MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM01O2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(12).
           05  QUOM-APPROVED-FLAG         PIC X.
           05  QUOM-SURVEYOR-REF          PIC X(12).
           05  QUOM-UPDATED-TS            PIC X(26).
           05  QUOM-CONTACT-EMAIL         PIC X(80).
           05  QUOM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOM-PRIORITY              PIC S9(9) COMP.
           05  QUOM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOM-INSURED-NAME          PIC X(60).
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOM-CREATED-BY            PIC X(12).
           05  QUOM-LINE-COUNT            PIC S9(9) COMP.
           05  QUOM-FILLER          PIC X(18).
