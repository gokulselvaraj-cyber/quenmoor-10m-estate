      * ==================================================================
      * COPYBOOK : LINR040U - BALTIC REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR040U.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(16).
           05  LINR-TREATY-REF            PIC X(12).
           05  LINR-INSURED-NAME          PIC X(60).
           05  LINR-PORT-OF-DISCHARGE     PIC X(5).
           05  LINR-LIEN-FLAG             PIC X.
           05  LINR-VOYAGE-REF            PIC X(16).
           05  LINR-APPROVED-FLAG         PIC X.
           05  LINR-PORT-OF-LOADING       PIC X(5).
           05  LINR-CURRENCY-CODE         PIC X(3).
           05  LINR-EFFECTIVE-DATE        PIC 9(8).
           05  LINR-EFFECTIVE-DATE-R REDEFINES LINR-EFFECTIVE-DATE.
               10  LINR-YYYY  PIC 9(4).
               10  LINR-MM    PIC 99.
               10  LINR-DD    PIC 99.
           05  LINR-PRIORITY              PIC S9(9) COMP.
           05  LINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINR-FILLER          PIC X(22).
