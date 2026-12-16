      * ==================================================================
      * COPYBOOK : RECL0898 - GULF1LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL0898.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-VOYAGE-REF            PIC X(16).
           05  RECL-BROKER-REF            PIC X(14).
           05  RECL-VESSEL-NAME           PIC X(40).
           05  RECL-APPROVED-FLAG         PIC X.
           05  RECL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-LIEN-FLAG             PIC X.
           05  RECL-CURRENCY-CODE         PIC X(3).
           05  RECL-EXPIRY-DATE           PIC 9(8).
           05  RECL-EXPIRY-DATE-R REDEFINES RECL-EXPIRY-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-FILLER          PIC X(36).
