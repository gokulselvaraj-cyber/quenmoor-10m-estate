      * ==================================================================
      * COPYBOOK : EXPI0479 - BALTIC INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI0479.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(10).
           05  EXPI-CREATED-BY            PIC X(12).
           05  EXPI-VOYAGE-REF            PIC X(16).
           05  EXPI-PORT-OF-LOADING       PIC X(5).
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-APPROVED-FLAG         PIC X.
           05  EXPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPI-TREATY-REF            PIC X(12).
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-EXPIRY-DATE           PIC 9(8).
           05  EXPI-EXPIRY-DATE-R REDEFINES EXPI-EXPIRY-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-PRIORITY              PIC S9(9) COMP.
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-EFFECTIVE-DATE        PIC 9(8).
           05  EXPI-EFFECTIVE-DATE-R REDEFINES EXPI-EFFECTIVE-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-FILLER          PIC X(37).
