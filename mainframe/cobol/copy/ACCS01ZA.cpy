      * ==================================================================
      * COPYBOOK : ACCS01ZA - AMER STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS01ZA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(10).
           05  ACCS-QUANTITY              PIC S9(9) COMP.
           05  ACCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCS-SURVEYOR-REF          PIC X(12).
           05  ACCS-EFFECTIVE-DATE        PIC 9(8).
           05  ACCS-EFFECTIVE-DATE-R REDEFINES ACCS-EFFECTIVE-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-TREATY-REF            PIC X(12).
           05  ACCS-APPROVED-FLAG         PIC X.
           05  ACCS-VESSEL-NAME           PIC X(40).
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-FILLER          PIC X(38).
