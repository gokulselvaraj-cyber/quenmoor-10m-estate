      * ==================================================================
      * COPYBOOK : JOUI07AE - IBERIA1INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI07AE.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(12).
           05  JOUI-EXPIRY-DATE           PIC 9(8).
           05  JOUI-EXPIRY-DATE-R REDEFINES JOUI-EXPIRY-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-EFFECTIVE-DATE        PIC 9(8).
           05  JOUI-EFFECTIVE-DATE-R REDEFINES JOUI-EFFECTIVE-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-PERIL-CODE            PIC X(4).
           05  JOUI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUI-PRIORITY              PIC S9(9) COMP.
           05  JOUI-BROKER-REF            PIC X(14).
           05  JOUI-COUNTRY-CODE          PIC X(2).
           05  JOUI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUI-FILLER          PIC X(30).
