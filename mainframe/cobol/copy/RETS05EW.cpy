      * ==================================================================
      * COPYBOOK : RETS05EW - EMEA1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS05EW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(16).
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-PORT-OF-DISCHARGE     PIC X(5).
           05  RETS-LIEN-FLAG             PIC X.
           05  RETS-INSURED-NAME          PIC X(60).
           05  RETS-BROKER-REF            PIC X(14).
           05  RETS-CANCELLED-FLAG        PIC X.
           05  RETS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETS-SURVEYOR-REF          PIC X(12).
           05  RETS-PERIL-CODE            PIC X(4).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETS-PORT-OF-LOADING       PIC X(5).
           05  RETS-FILLER          PIC X(24).
