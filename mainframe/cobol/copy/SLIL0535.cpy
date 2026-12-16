      * ==================================================================
      * COPYBOOK : SLIL0535 - EMEA1LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL0535.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIL-UPDATED-TS            PIC X(26).
           05  SLIL-PRIORITY              PIC S9(9) COMP.
           05  SLIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-LINE-COUNT            PIC S9(9) COMP.
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-FILLER          PIC X(33).
