      * ==================================================================
      * COPYBOOK : REFM03OV - GULF MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM03OV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(16).
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-CANCELLED-FLAG        PIC X.
           05  REFM-PRIORITY              PIC S9(9) COMP.
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-INSURED-NAME          PIC X(60).
           05  REFM-PORT-OF-LOADING       PIC X(5).
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-APPROVED-FLAG         PIC X.
           05  REFM-FILLER          PIC X(23).
