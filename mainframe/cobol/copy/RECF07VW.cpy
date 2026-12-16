      * ==================================================================
      * COPYBOOK : RECF07VW - GULF1FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF07VW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-CONTACT-EMAIL         PIC X(80).
           05  RECF-VESSEL-NAME           PIC X(40).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-FILLER          PIC X(36).
