      * ==================================================================
      * COPYBOOK : EXCF02OD - NORDIC FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF02OD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-TREATY-REF            PIC X(12).
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-REMARKS               PIC X(120).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-FILLER          PIC X(29).
