      * ==================================================================
      * COPYBOOK : EXPH02ZX - IBERIA HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH02ZX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(10).
           05  EXPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPH-PORT-OF-LOADING       PIC X(5).
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-PRIORITY              PIC S9(9) COMP.
           05  EXPH-CANCELLED-FLAG        PIC X.
           05  EXPH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-CREATED-BY            PIC X(12).
           05  EXPH-VOYAGE-REF            PIC X(16).
           05  EXPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPH-FILLER          PIC X(37).
