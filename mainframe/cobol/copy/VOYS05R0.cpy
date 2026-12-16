      * ==================================================================
      * COPYBOOK : VOYS05R0 - APAC1STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS05R0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(16).
           05  VOYS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYS-CANCELLED-FLAG        PIC X.
           05  VOYS-LINE-COUNT            PIC S9(9) COMP.
           05  VOYS-REMARKS               PIC X(120).
           05  VOYS-CURRENCY-CODE         PIC X(3).
           05  VOYS-UPDATED-TS            PIC X(26).
           05  VOYS-VESSEL-NAME           PIC X(40).
           05  VOYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYS-PRIORITY              PIC S9(9) COMP.
           05  VOYS-FILLER          PIC X(28).
