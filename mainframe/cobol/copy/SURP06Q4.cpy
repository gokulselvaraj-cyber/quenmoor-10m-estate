      * ==================================================================
      * COPYBOOK : SURP06Q4 - NORDIC1PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP06Q4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(10).
           05  SURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURP-PORT-OF-DISCHARGE     PIC X(5).
           05  SURP-STATUS-CODE           PIC X(3).
           05  SURP-PERIL-CODE            PIC X(4).
           05  SURP-VESSEL-NAME           PIC X(40).
           05  SURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-FILLER          PIC X(20).
