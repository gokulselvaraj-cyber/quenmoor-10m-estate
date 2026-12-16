      * ==================================================================
      * COPYBOOK : INSS05UM - APAC1STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS05UM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-APPROVED-FLAG         PIC X.
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(38).
