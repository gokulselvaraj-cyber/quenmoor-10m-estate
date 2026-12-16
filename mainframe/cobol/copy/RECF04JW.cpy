      * ==================================================================
      * COPYBOOK : RECF04JW - LEVANT FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF04JW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-CONTACT-EMAIL         PIC X(80).
           05  RECF-VOYAGE-REF            PIC X(16).
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-STATUS-CODE           PIC X(3).
           05  RECF-PORT-OF-DISCHARGE     PIC X(5).
           05  RECF-FILLER          PIC X(36).
