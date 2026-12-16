      * ==================================================================
      * COPYBOOK : RECP06JK - AMER1PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP06JK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECP-VOYAGE-REF            PIC X(16).
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-INSURED-NAME          PIC X(60).
           05  RECP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-CURRENCY-CODE         PIC X(3).
           05  RECP-APPROVED-FLAG         PIC X.
           05  RECP-FILLER          PIC X(24).
