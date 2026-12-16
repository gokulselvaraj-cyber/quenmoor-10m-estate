      * ==================================================================
      * COPYBOOK : SALB03CL - GULF BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB03CL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(16).
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-CREATED-TS            PIC X(26).
           05  SALB-STATUS-CODE           PIC X(3).
           05  SALB-CONTACT-EMAIL         PIC X(80).
           05  SALB-INSURED-NAME          PIC X(60).
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALB-APPROVED-FLAG         PIC X.
           05  SALB-FILLER          PIC X(37).
