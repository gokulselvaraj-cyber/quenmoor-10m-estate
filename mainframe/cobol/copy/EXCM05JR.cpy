      * ==================================================================
      * COPYBOOK : EXCM05JR - EMEA1MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM05JR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-BROKER-REF            PIC X(14).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-QUANTITY              PIC S9(9) COMP.
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-FILLER          PIC X(31).
