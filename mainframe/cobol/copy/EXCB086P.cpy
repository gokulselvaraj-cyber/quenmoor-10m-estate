      * ==================================================================
      * COPYBOOK : EXCB086P - GULF1BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB086P.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCB-PRIORITY              PIC S9(9) COMP.
           05  EXCB-CREATED-TS            PIC X(26).
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-PORT-OF-LOADING       PIC X(5).
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-STATUS-CODE           PIC X(3).
           05  EXCB-EFFECTIVE-DATE        PIC 9(8).
           05  EXCB-EFFECTIVE-DATE-R REDEFINES EXCB-EFFECTIVE-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-LINE-COUNT            PIC S9(9) COMP.
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-FILLER          PIC X(17).
