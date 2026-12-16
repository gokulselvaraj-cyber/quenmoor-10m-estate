      * ==================================================================
      * COPYBOOK : EXPH05RX - APAC1HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH05RX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(16).
           05  EXPH-PERIL-CODE            PIC X(4).
           05  EXPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-INSURED-NAME          PIC X(60).
           05  EXPH-VOYAGE-REF            PIC X(16).
           05  EXPH-APPROVED-FLAG         PIC X.
           05  EXPH-PORT-OF-LOADING       PIC X(5).
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-LIEN-FLAG             PIC X.
           05  EXPH-QUANTITY              PIC S9(9) COMP.
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-LINE-COUNT            PIC S9(9) COMP.
           05  EXPH-FILLER          PIC X(37).
