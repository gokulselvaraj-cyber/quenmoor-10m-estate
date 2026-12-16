      * ==================================================================
      * COPYBOOK : EXPH07FX - IBERIA1HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH07FX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(16).
           05  EXPH-CANCELLED-FLAG        PIC X.
           05  EXPH-CREATED-BY            PIC X(12).
           05  EXPH-CONTACT-EMAIL         PIC X(80).
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-INSURED-NAME          PIC X(60).
           05  EXPH-VOYAGE-REF            PIC X(16).
           05  EXPH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-CREATED-TS            PIC X(26).
           05  EXPH-FILLER          PIC X(37).
