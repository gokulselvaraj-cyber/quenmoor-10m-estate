      * ==================================================================
      * COPYBOOK : COML05KI - APAC1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML05KI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-LIEN-FLAG             PIC X.
           05  COML-VOYAGE-REF            PIC X(16).
           05  COML-APPROVED-FLAG         PIC X.
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COML-QUANTITY              PIC S9(9) COMP.
           05  COML-CREATED-BY            PIC X(12).
           05  COML-FILLER          PIC X(34).
