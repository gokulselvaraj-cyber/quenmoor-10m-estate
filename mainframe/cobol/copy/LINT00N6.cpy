      * ==================================================================
      * COPYBOOK : LINT00N6 - EMEA TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT00N6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(10).
           05  LINT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINT-VOYAGE-REF            PIC X(16).
           05  LINT-PORT-OF-DISCHARGE     PIC X(5).
           05  LINT-LIEN-FLAG             PIC X.
           05  LINT-VESSEL-NAME           PIC X(40).
           05  LINT-TREATY-REF            PIC X(12).
           05  LINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINT-SURVEYOR-REF          PIC X(12).
           05  LINT-STATUS-CODE           PIC X(3).
           05  LINT-FILLER          PIC X(34).
