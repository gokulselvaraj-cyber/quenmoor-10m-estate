      * ==================================================================
      * COPYBOOK : SURO00W4 - EMEA OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO00W4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-VESSEL-NAME           PIC X(40).
           05  SURO-UPDATED-TS            PIC X(26).
           05  SURO-CANCELLED-FLAG        PIC X.
           05  SURO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURO-VOYAGE-REF            PIC X(16).
           05  SURO-TREATY-REF            PIC X(12).
           05  SURO-LINE-COUNT            PIC S9(9) COMP.
           05  SURO-APPROVED-FLAG         PIC X.
           05  SURO-CURRENCY-CODE         PIC X(3).
           05  SURO-FILLER          PIC X(20).
