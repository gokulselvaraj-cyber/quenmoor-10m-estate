      * ==================================================================
      * COPYBOOK : COML01OI - AMER LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML01OI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(16).
           05  COML-LIEN-FLAG             PIC X.
           05  COML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COML-APPROVED-FLAG         PIC X.
           05  COML-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COML-QUANTITY              PIC S9(9) COMP.
           05  COML-CONTACT-EMAIL         PIC X(80).
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-FILLER          PIC X(34).
