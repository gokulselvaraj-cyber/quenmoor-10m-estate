      * ==================================================================
      * COPYBOOK : RETP074K - NORDIC1PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP074K.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(16).
           05  RETP-CURRENCY-CODE         PIC X(3).
           05  RETP-VESSEL-NAME           PIC X(40).
           05  RETP-COUNTRY-CODE          PIC X(2).
           05  RETP-VOYAGE-REF            PIC X(16).
           05  RETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETP-PORT-OF-DISCHARGE     PIC X(5).
           05  RETP-CANCELLED-FLAG        PIC X.
           05  RETP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETP-REMARKS               PIC X(120).
           05  RETP-LIEN-FLAG             PIC X.
           05  RETP-QUANTITY              PIC S9(9) COMP.
           05  RETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETP-FILLER          PIC X(36).
