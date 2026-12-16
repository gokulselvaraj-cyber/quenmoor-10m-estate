      * ==================================================================
      * COPYBOOK : INSP05WA - APAC1PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP05WA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-FILLER          PIC X(26).
