      * ==================================================================
      * COPYBOOK : RECF02BW - NORDIC FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF02BW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-REMARKS               PIC X(120).
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
