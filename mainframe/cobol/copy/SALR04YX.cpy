      * ==================================================================
      * COPYBOOK : SALR04YX - LEVANT REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR04YX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(12).
           05  SALR-VESSEL-NAME           PIC X(40).
           05  SALR-PRIORITY              PIC S9(9) COMP.
           05  SALR-PORT-OF-DISCHARGE     PIC X(5).
           05  SALR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALR-COUNTRY-CODE          PIC X(2).
           05  SALR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALR-PORT-OF-LOADING       PIC X(5).
           05  SALR-QUANTITY              PIC S9(9) COMP.
           05  SALR-LINE-COUNT            PIC S9(9) COMP.
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-SURVEYOR-REF          PIC X(12).
           05  SALR-FILLER          PIC X(25).
