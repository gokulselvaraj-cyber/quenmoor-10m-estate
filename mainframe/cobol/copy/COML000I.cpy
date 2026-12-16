      * ==================================================================
      * COPYBOOK : COML000I - LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML000I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COML-CONTACT-EMAIL         PIC X(80).
           05  COML-SURVEYOR-REF          PIC X(12).
           05  COML-INSURED-NAME          PIC X(60).
           05  COML-CREATED-BY            PIC X(12).
           05  COML-PRIORITY              PIC S9(9) COMP.
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-EFFECTIVE-DATE        PIC 9(8).
           05  COML-EFFECTIVE-DATE-R REDEFINES COML-EFFECTIVE-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-STATUS-CODE           PIC X(3).
           05  COML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COML-FILLER          PIC X(34).
