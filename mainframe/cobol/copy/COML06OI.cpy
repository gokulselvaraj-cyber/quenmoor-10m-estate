      * ==================================================================
      * COPYBOOK : COML06OI - NORDIC1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML06OI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(10).
           05  COML-CANCELLED-FLAG        PIC X.
           05  COML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COML-LINE-COUNT            PIC S9(9) COMP.
           05  COML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COML-CONTACT-EMAIL         PIC X(80).
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-EXPIRY-DATE           PIC 9(8).
           05  COML-EXPIRY-DATE-R REDEFINES COML-EXPIRY-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-TREATY-REF            PIC X(12).
           05  COML-CREATED-BY            PIC X(12).
           05  COML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COML-REMARKS               PIC X(120).
           05  COML-FILLER          PIC X(34).
