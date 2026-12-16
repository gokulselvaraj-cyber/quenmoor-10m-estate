      * ==================================================================
      * COPYBOOK : INSF03WM - BALTIC FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF03WM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-FILLER          PIC X(38).
