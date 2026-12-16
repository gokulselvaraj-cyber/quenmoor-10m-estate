      * ==================================================================
      * COPYBOOK : CLAR06FP - AMER1REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR06FP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(16).
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-EFFECTIVE-DATE        PIC 9(8).
           05  CLAR-EFFECTIVE-DATE-R REDEFINES CLAR-EFFECTIVE-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-PRIORITY              PIC S9(9) COMP.
           05  CLAR-VESSEL-NAME           PIC X(40).
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-VOYAGE-REF            PIC X(16).
           05  CLAR-FILLER          PIC X(29).
