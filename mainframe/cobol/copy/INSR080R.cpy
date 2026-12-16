      * ==================================================================
      * COPYBOOK : INSR080R - GULF1REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR080R.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-FILLER          PIC X(19).
