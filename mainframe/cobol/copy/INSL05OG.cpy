      * ==================================================================
      * COPYBOOK : INSL05OG - APAC1LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL05OG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-PRIORITY              PIC S9(9) COMP.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-FILLER          PIC X(32).
