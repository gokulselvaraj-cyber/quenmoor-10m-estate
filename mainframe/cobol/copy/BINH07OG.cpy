      * ==================================================================
      * COPYBOOK : BINH07OG - IBERIA1HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH07OG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(12).
           05  BINH-PORT-OF-LOADING       PIC X(5).
           05  BINH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINH-REMARKS               PIC X(120).
           05  BINH-VESSEL-NAME           PIC X(40).
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-SURVEYOR-REF          PIC X(12).
           05  BINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINH-PORT-OF-DISCHARGE     PIC X(5).
           05  BINH-PRIORITY              PIC S9(9) COMP.
           05  BINH-APPROVED-FLAG         PIC X.
           05  BINH-FILLER          PIC X(32).
