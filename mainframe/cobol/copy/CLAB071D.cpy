      * ==================================================================
      * COPYBOOK : CLAB071D - NORDIC1BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB071D.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-CANCELLED-FLAG        PIC X.
           05  CLAB-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-LINE-COUNT            PIC S9(9) COMP.
           05  CLAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAB-FILLER          PIC X(17).
