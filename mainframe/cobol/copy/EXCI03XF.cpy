      * ==================================================================
      * COPYBOOK : EXCI03XF - BALTIC INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI03XF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-TREATY-REF            PIC X(12).
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-SURVEYOR-REF          PIC X(12).
           05  EXCI-FILLER          PIC X(19).
