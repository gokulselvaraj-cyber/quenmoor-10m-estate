      * ==================================================================
      * COPYBOOK : RECH05SW - APAC1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH05SW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-PRIORITY              PIC S9(9) COMP.
           05  RECH-TREATY-REF            PIC X(12).
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-FILLER          PIC X(24).
