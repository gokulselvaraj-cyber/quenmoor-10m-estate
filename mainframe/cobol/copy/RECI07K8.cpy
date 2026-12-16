      * ==================================================================
      * COPYBOOK : RECI07K8 - IBERIA1INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI07K8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECI-EFFECTIVE-DATE        PIC 9(8).
           05  RECI-EFFECTIVE-DATE-R REDEFINES RECI-EFFECTIVE-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-APPROVED-FLAG         PIC X.
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-FILLER          PIC X(24).
