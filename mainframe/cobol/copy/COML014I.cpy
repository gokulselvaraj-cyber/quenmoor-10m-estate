      * ==================================================================
      * COPYBOOK : COML014I - APAC LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML014I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(16).
           05  COML-CONTACT-EMAIL         PIC X(80).
           05  COML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COML-EFFECTIVE-DATE        PIC 9(8).
           05  COML-EFFECTIVE-DATE-R REDEFINES COML-EFFECTIVE-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-APPROVED-FLAG         PIC X.
           05  COML-BROKER-REF            PIC X(14).
           05  COML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-FILLER          PIC X(34).
