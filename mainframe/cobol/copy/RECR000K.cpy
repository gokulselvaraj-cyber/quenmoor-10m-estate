      * ==================================================================
      * COPYBOOK : RECR000K - REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR000K.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-EXPIRY-DATE           PIC 9(8).
           05  RECR-EXPIRY-DATE-R REDEFINES RECR-EXPIRY-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-PRIORITY              PIC S9(9) COMP.
           05  RECR-LINE-COUNT            PIC S9(9) COMP.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-REMARKS               PIC X(120).
           05  RECR-VESSEL-NAME           PIC X(40).
           05  RECR-INSURED-NAME          PIC X(60).
           05  RECR-FILLER          PIC X(36).
