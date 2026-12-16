      * ==================================================================
      * COPYBOOK : ACCR02PY - NORDIC REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR02PY.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(16).
           05  ACCR-PRIORITY              PIC S9(9) COMP.
           05  ACCR-VESSEL-NAME           PIC X(40).
           05  ACCR-LINE-COUNT            PIC S9(9) COMP.
           05  ACCR-APPROVED-FLAG         PIC X.
           05  ACCR-SURVEYOR-REF          PIC X(12).
           05  ACCR-PORT-OF-LOADING       PIC X(5).
           05  ACCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCR-CREATED-TS            PIC X(26).
           05  ACCR-CANCELLED-FLAG        PIC X.
           05  ACCR-INSURED-NAME          PIC X(60).
           05  ACCR-FILLER          PIC X(38).
