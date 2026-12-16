      * ==================================================================
      * COPYBOOK : RECL0118 - EMEA LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL0118.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(16).
           05  RECL-PRIORITY              PIC S9(9) COMP.
           05  RECL-STATUS-CODE           PIC X(3).
           05  RECL-VOYAGE-REF            PIC X(16).
           05  RECL-CANCELLED-FLAG        PIC X.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-PORT-OF-DISCHARGE     PIC X(5).
           05  RECL-EFFECTIVE-DATE        PIC 9(8).
           05  RECL-EFFECTIVE-DATE-R REDEFINES RECL-EFFECTIVE-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-LIEN-FLAG             PIC X.
           05  RECL-FILLER          PIC X(36).
