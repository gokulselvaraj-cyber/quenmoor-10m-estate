      * ==================================================================
      * COPYBOOK : INSR04OR - LEVANT REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR04OR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-VOYAGE-REF            PIC X(16).
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(19).
