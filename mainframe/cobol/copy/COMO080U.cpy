      * ==================================================================
      * COPYBOOK : COMO080U - GULF1OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO080U.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(12).
           05  COMO-PORT-OF-LOADING       PIC X(5).
           05  COMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMO-LIEN-FLAG             PIC X.
           05  COMO-CURRENCY-CODE         PIC X(3).
           05  COMO-LINE-COUNT            PIC S9(9) COMP.
           05  COMO-VOYAGE-REF            PIC X(16).
           05  COMO-INSURED-NAME          PIC X(60).
           05  COMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMO-PORT-OF-DISCHARGE     PIC X(5).
           05  COMO-QUANTITY              PIC S9(9) COMP.
           05  COMO-FILLER          PIC X(22).
