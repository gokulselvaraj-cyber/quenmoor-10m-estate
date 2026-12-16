      * ==================================================================
      * COPYBOOK : LIMH08BQ - GULF1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH08BQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMH-PRIORITY              PIC S9(9) COMP.
           05  LIMH-LINE-COUNT            PIC S9(9) COMP.
           05  LIMH-STATUS-CODE           PIC X(3).
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-TREATY-REF            PIC X(12).
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-CONTACT-EMAIL         PIC X(80).
           05  LIMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-SURVEYOR-REF          PIC X(12).
           05  LIMH-FILLER          PIC X(30).
