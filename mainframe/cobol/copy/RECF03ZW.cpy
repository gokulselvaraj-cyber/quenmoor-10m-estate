      * ==================================================================
      * COPYBOOK : RECF03ZW - BALTIC FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF03ZW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-STATUS-CODE           PIC X(3).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
