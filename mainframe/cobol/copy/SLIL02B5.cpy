      * ==================================================================
      * COPYBOOK : SLIL02B5 - NORDIC LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL02B5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(12).
           05  SLIL-PRIORITY              PIC S9(9) COMP.
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-INSURED-NAME          PIC X(60).
           05  SLIL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIL-COUNTRY-CODE          PIC X(2).
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-PORT-OF-LOADING       PIC X(5).
           05  SLIL-FILLER          PIC X(33).
