      * ==================================================================
      * COPYBOOK : PREI07P5 - IBERIA1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI07P5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-CONTACT-EMAIL         PIC X(80).
           05  PREI-CREATED-BY            PIC X(12).
           05  PREI-APPROVED-FLAG         PIC X.
           05  PREI-BROKER-REF            PIC X(14).
           05  PREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREI-CANCELLED-FLAG        PIC X.
           05  PREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREI-REMARKS               PIC X(120).
           05  PREI-VOYAGE-REF            PIC X(16).
           05  PREI-CURRENCY-CODE         PIC X(3).
           05  PREI-PRIORITY              PIC S9(9) COMP.
           05  PREI-SURVEYOR-REF          PIC X(12).
           05  PREI-FILLER          PIC X(33).
