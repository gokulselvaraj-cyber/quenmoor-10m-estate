      * ==================================================================
      * COPYBOOK : EXCT04RD - LEVANT TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT04RD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-QUANTITY              PIC S9(9) COMP.
           05  EXCT-PRIORITY              PIC S9(9) COMP.
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-EXPIRY-DATE           PIC 9(8).
           05  EXCT-EXPIRY-DATE-R REDEFINES EXCT-EXPIRY-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-FILLER          PIC X(17).
