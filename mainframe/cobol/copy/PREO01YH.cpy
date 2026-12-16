      * ==================================================================
      * COPYBOOK : PREO01YH - AMER OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO01YH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(16).
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-COUNTRY-CODE          PIC X(2).
           05  PREO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREO-SURVEYOR-REF          PIC X(12).
           05  PREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-BROKER-REF            PIC X(14).
           05  PREO-FILLER          PIC X(33).
