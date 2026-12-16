      * ==================================================================
      * COPYBOOK : SALP05XX - APAC1PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP05XX.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(16).
           05  SALP-INSURED-NAME          PIC X(60).
           05  SALP-VESSEL-NAME           PIC X(40).
           05  SALP-CREATED-BY            PIC X(12).
           05  SALP-SURVEYOR-REF          PIC X(12).
           05  SALP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALP-CANCELLED-FLAG        PIC X.
           05  SALP-APPROVED-FLAG         PIC X.
           05  SALP-LIEN-FLAG             PIC X.
           05  SALP-PORT-OF-DISCHARGE     PIC X(5).
           05  SALP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALP-PORT-OF-LOADING       PIC X(5).
           05  SALP-FILLER          PIC X(37).
