      * ==================================================================
      * COPYBOOK : ACCS05BA - EMEA1STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS05BA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(12).
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCS-BROKER-REF            PIC X(14).
           05  ACCS-CREATED-TS            PIC X(26).
           05  ACCS-COUNTRY-CODE          PIC X(2).
           05  ACCS-TREATY-REF            PIC X(12).
           05  ACCS-CURRENCY-CODE         PIC X(3).
           05  ACCS-EFFECTIVE-DATE        PIC 9(8).
           05  ACCS-EFFECTIVE-DATE-R REDEFINES ACCS-EFFECTIVE-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-SURVEYOR-REF          PIC X(12).
           05  ACCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCS-FILLER          PIC X(38).
