      * ==================================================================
      * COPYBOOK : RECF03FW - GULF FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF03FW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-FILLER          PIC X(36).
